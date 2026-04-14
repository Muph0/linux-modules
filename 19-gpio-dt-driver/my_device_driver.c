#include "linux/dev_printk.h"
#include "linux/err.h"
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

static struct gpio_desc *led, *button;

// 2. Implement a proble and a remove function
static int my_dev_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	dev_info(dev, "device probe called.\n");

	int status = 0;
	led = gpiod_get(dev, "led", GPIOD_OUT_LOW);
	if (IS_ERR(led)) {
		dev_err(dev, "could not get led-gpio property\n");
		return PTR_ERR(led);
	}

	button = gpiod_get(dev, "button", GPIOD_IN);
	if (IS_ERR(button)) {
		dev_err(dev, "could not get led-gpio property\n");
		gpiod_put(led);
		return PTR_ERR(button);
	}

	gpiod_set_value(led, 1);
	status = gpiod_get_value(button);

	dev_info(dev, "Button is %spressed\n", status ? "" : "not ");

	return 0;
}
static void my_dev_remove(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	dev_info(dev, "device remove called.\n");
	gpiod_set_value(led, 0);
	gpiod_put(led);
	gpiod_put(button);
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
