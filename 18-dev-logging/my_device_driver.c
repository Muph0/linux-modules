#include "linux/dev_printk.h"
#include <linux/init.h>
#include <linux/mod_devicetable.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/printk.h>
#include <linux/property.h>

#define MY_NAME "my_device_driver"
#define MY_FAILED MY_NAME " - failed "

// Same steps for all drivers (USB, I2C, DT, ...):

// 1. Name all the compatible devices
static const struct of_device_id my_dev_ids[] = {
	{.compatible = "dimlight,mydev"},
	{} // empty element marks the end of list
};
MODULE_DEVICE_TABLE(of, my_dev_ids);

// 2. Implement a proble and a remove function
static int my_dev_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;

	dev_info(dev, "Probe called\n");
	dev_warn(dev, "This is a warning.\n");
	dev_err(dev, "This is a error.\n");

	if (!device_property_present(dev, "int_var")) {
		pr_err(MY_FAILED "to get int_var property\n.");
		return -1;
	}

	if (!device_property_present(dev, "string_var")) {
		pr_err(MY_FAILED "to get string_var property\n.");
		return -1;
	}

	u32 int_var = 0;
	int status = device_property_read_u32(dev, "int_var", &int_var);
	if (status) {
		pr_err(MY_FAILED "to read read int_var\n");
		return status;
	}

	const char *string_var = 0;
	status = device_property_read_string(dev, "string_var", &string_var);
	if (status) {
		pr_err(MY_FAILED "to read read string_var\n");
		return status;
	}

	pr_info(MY_NAME " - int_var: %d\n", int_var);
	pr_info(MY_NAME " - string_var: %s\n", string_var);

	return 0;
}
static void my_dev_remove(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "Device remove called.\n");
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


#if 0
static int __init my_init(void)
{
	pr_info(MY_NAME " - INIT.\n");
	return platform_driver_register(&my_dev_driver);
}

static void __exit hello_cdev_exit(void)
{
	pr_err(MY_NAME " - EXIT.\n");
	platform_driver_unregister(&my_dev_driver);
}

module_init(my_init);
module_exit(hello_cdev_exit);

#else
module_platform_driver(my_dev_driver);
#endif

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Name");
MODULE_DESCRIPTION("An example of a device tree driver.");
