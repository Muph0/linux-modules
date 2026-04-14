#include <linux/delay.h>
#include <linux/i2c.h>
#include <linux/miscdevice.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/string.h>
#include <linux/uaccess.h>

#define MY_NAME "my_htu21d_driver"

// Mode bitmask flags
#define HTU21D_MODE_TEMP BIT(0)
#define HTU21D_MODE_HUMID BIT(1)
#define HTU21D_MODE_DEWPOINT BIT(2)

enum htu21d_cmd {
	// Temperature Measurement (Hold master)
	HTU21D_CMD_MTEMP_HOLD = 0xE3,
	HTU21D_CMD_MHUMID_HOLD = 0xE5, // Humidity Measurement (Hold master)
	HTU21D_CMD_MTEMP = 0xF3,  // Temperature Measurement (No Hold master)
	HTU21D_CMD_MHUMID = 0xF5, // Humidity Measurement (No Hold master)
	HTU21D_CMD_WUSER = 0xE6,  // Write user register
	HTU21D_CMD_RUSER = 0xE7,  // Read user register
	HTU21D_CMD_RESET = 0xFE,  // Soft Reset

	HTU21D_CMD_SERIALNO1 = 0xFC, // Get chip serial number
	HTU21D_CMD_SERIALNO2 = 0xC9,
};

// 1. Name all the compatible devices
static const struct of_device_id my_dev_ids[] = {
	{.compatible = "meas,htu21d"}, {.compatible = "meas,htu21df"}, {}};
MODULE_DEVICE_TABLE(of, my_dev_ids);

struct htu21d_data {
	struct i2c_client *client;
	struct miscdevice mdev;
	u8 mode;
	struct mutex mode_lock;
};

// Helper to read from sensor
static int read_sensor(struct i2c_client *client, u8 command, u16 *val)
{
	u8 buf[3];
	// 1. Send measurement command
	i2c_master_send(client, &command, 1);
	msleep(50); // HTU21D needs time to measure

	// 2. Read 3 bytes (MSB, LSB, Checksum)
	if (i2c_master_recv(client, buf, 3) != 3) {
		return -EIO;
	}

	*val = (buf[0] << 8) | (buf[1] & 0xFC); // Clear status bits
	return 0;
}

static inline struct htu21d_data *to_htu_data(struct file *fp)
{
	struct miscdevice *m = fp->private_data;
	return container_of(m, struct htu21d_data, mdev);
}

static ssize_t htu_read(struct file *fp, char __user *user, size_t len,
			loff_t *off)
{
	struct htu21d_data *priv = to_htu_data(fp);
	char text[128];
	int pos = 0;
	u8 mode;

	mutex_lock(&priv->mode_lock);
	mode = priv->mode;
	mutex_unlock(&priv->mode_lock);

	if (mode & HTU21D_MODE_TEMP) {
		u16 raw_temp;

		if (read_sensor(priv->client, HTU21D_CMD_MTEMP, &raw_temp)) {
			return -EIO;
		}

		// Datasheet formula:
		// Temp = -46.85 + 175.72 * (raw / 65536)
		long temp_c = -4685 + (17572 * (long)raw_temp / 65536);
		pos += snprintf(text + pos, sizeof(text) - pos,
				"T=%s%ld.%02ld\n", (temp_c < 0) ? "-" : "",
				abs(temp_c) / 100, abs(temp_c) % 100);
	}

	if (mode & HTU21D_MODE_HUMID) {
		u16 raw_humid;

		if (read_sensor(priv->client, HTU21D_CMD_MHUMID, &raw_humid)) {
			return -EIO;
		}

		// Datasheet formula:
		// RH% = -6 + 125 * (raw / 65536)
		long humid = -600 + (12500 * (long)raw_humid / 65536);
		pos += snprintf(text + pos, sizeof(text) - pos,
				"H=%s%ld.%02ld\n", (humid < 0) ? "-" : "",
				abs(humid) / 100, abs(humid) % 100);
	}

	// HTU21D_MODE_DEWPOINT: togglable but computation/reporting not yet
	// implemented

	return simple_read_from_buffer(user, len, off, text, pos);
}

static ssize_t htu_write(struct file *fp, const char __user *user, size_t len,
			 loff_t *off)
{
	struct htu21d_data *priv = to_htu_data(fp);
	// Longest valid input: "temp,humid,dewpoint\n" = 20 chars; 64 is plenty
	char buf[64];
	char *p, *token;
	u8 new_mode = 0;

	if (len == 0 || len >= sizeof(buf))
		return -EINVAL;

	if (copy_from_user(buf, user, len))
		return -EFAULT;

	buf[len] = '\0';

	// Strip a single trailing newline so "echo temp > /dev/htu21d" works
	if (len > 0 && buf[len - 1] == '\n')
		buf[len - 1] = '\0';

	p = buf;
	while ((token = strsep(&p, ",")) != NULL) {
		if (strcmp(token, "temp") == 0)
			new_mode |= HTU21D_MODE_TEMP;
		else if (strcmp(token, "humid") == 0)
			new_mode |= HTU21D_MODE_HUMID;
		else if (strcmp(token, "dewpoint") == 0)
			new_mode |= HTU21D_MODE_DEWPOINT;
		// Unrecognised tokens are silently ignored
	}

	mutex_lock(&priv->mode_lock);
	priv->mode = new_mode;
	mutex_unlock(&priv->mode_lock);

	return len;
}

static const struct file_operations fops = {
	.read = htu_read,
	.write = htu_write,
};

// 2. Implement a probe and a remove function
static int my_dev_probe(struct i2c_client *client)
{
	struct device *dev = &client->dev;
	dev_info(dev, "Device probe called.\n");

	// Read HTU21D's serial number to check compat
	u8 cmd[] = {HTU21D_CMD_SERIALNO1, HTU21D_CMD_SERIALNO2};
	u8 resp[6];
	struct i2c_msg probe_trans[2] = {{
						 .addr = client->addr,
						 .flags = 0, // Write
						 .len = sizeof(cmd),
						 .buf = cmd,
					 },
					 {
						 .addr = client->addr,
						 .flags = I2C_M_RD, // Read
						 .len = sizeof(resp),
						 .buf = resp,
					 }};

	int sent = i2c_transfer(client->adapter, probe_trans, 2);
	if (sent != 2) {
		dev_err(&client->dev, "I2C probe failed: no response.\n");
		return (sent < 0) ? sent : -ENODEV;
	}

	// Verify the first byte is 0x32
	if (resp[0] != 0x32) {
		dev_err(&client->dev,
			"Device ID mismatch: expected 0x32, got 0x%02x\n",
			resp[0]);
		return -ENODEV;
	}

	struct htu21d_data *priv =
		devm_kzalloc(dev, sizeof(struct htu21d_data), GFP_KERNEL);
	if (!priv) {
		return -ENOMEM;
	}

	priv->client = client;
	priv->mode = HTU21D_MODE_TEMP; // Default: temperature only
	mutex_init(&priv->mode_lock);

	priv->mdev.fops = &fops;
	priv->mdev.minor = MISC_DYNAMIC_MINOR;
	priv->mdev.name = "htu21d";

	int status = misc_register(&priv->mdev);
	if (status) {
		dev_err(dev, "could not register miscdev.\n");
		return -ENODEV;
	}

	dev_info(dev, "Device '%s' detected.\n", priv->mdev.name);
	i2c_set_clientdata(client, priv);
	return 0;
}

static void my_dev_remove(struct i2c_client *client)
{
	struct device *dev = &client->dev;
	dev_info(dev, "device remove called.\n");

	struct htu21d_data *priv = i2c_get_clientdata(client);
	misc_deregister(&priv->mdev);
}

// 3. Bundle compatible devices, probe, and remove in driver struct
static struct i2c_driver htu21d_driver = {
	.probe = my_dev_probe,
	.remove = my_dev_remove,
	.driver =
		{
			.name = "htu21d_driver",
			.of_match_table = my_dev_ids,
		},
};

// 4. Register the driver at the OS
module_i2c_driver(htu21d_driver);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Name");
MODULE_DESCRIPTION("An example of a device tree driver.");
