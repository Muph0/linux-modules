#include <linux/gpio/consumer.h>
#include <linux/init.h>
#include <linux/mod_devicetable.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/printk.h>

#define MY_NAME "my_device_driver"
#define MY_ERR MY_NAME " - failed "

// Same steps for all drivers (USB, I2C, DT, ...):

// 1. Name all the compatible devices
static const struct of_device_id my_dev_ids[] = {
	{.compatible = "dimlight,mydev"},
	{} // empty element marks the end of list
};
MODULE_DEVICE_TABLE(of, my_dev_ids);

struct my_dev_data {
	struct gpio_desc *led;
	struct gpio_desc *button;
};

// 2. Implement a proble and a remove function
static int my_dev_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	dev_info(dev, "device probe called.\n");

	struct my_dev_data *priv =
		devm_kzalloc(dev, sizeof(struct my_dev_data), GFP_KERNEL);
	if (!priv) {
		dev_err(dev, "Out of memory.\n");
		return ENOMEM;
	}

	priv->led = gpiod_get(dev, "led", GPIOD_OUT_LOW);
	if (IS_ERR(priv->led)) {
		dev_err(dev, "could not get led-gpio property\n");
		return PTR_ERR(priv->led);
	}

	priv->button = gpiod_get(dev, "button", GPIOD_IN);
	if (IS_ERR(priv->button)) {
		dev_err(dev, "could not get led-gpio property\n");
		gpiod_put(priv->led);
		return PTR_ERR(priv->button);
	}

	gpiod_set_value(priv->led, 1);
	int status = gpiod_get_value(priv->button);

	dev_info(dev, "Button is %spressed\n", status ? "" : "not ");
	platform_set_drvdata(pdev, priv);

	return 0;
}
static void my_dev_remove(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	dev_info(dev, "device remove called.\n");

	struct my_dev_data *priv = platform_get_drvdata(pdev);
	gpiod_set_value(priv->led, 0);
	gpiod_put(priv->led);
	gpiod_put(priv->button);
}

// 3. Bundle compatible devices, probe, and remove in driver struct
static struct platform_driver my_dev_driver = {
	.probe = my_dev_probe,
	.remove = my_dev_remove,
	.driver =
		{
			.name = "my_dev_driver",
			.of_match_table = my_dev_ids,
		},
};

// 4. Register the driver at the OS
static int __init my_init(void)
{
	pr_info(MY_NAME " loaded.\n");
	return platform_driver_register(&my_dev_driver);
}

static void __exit hello_cdev_exit(void)
{
	pr_err(MY_NAME " unloaded.\n");
	platform_driver_unregister(&my_dev_driver);
}

module_init(my_init);
module_exit(hello_cdev_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Name");
MODULE_DESCRIPTION("An example of a device tree driver.");
