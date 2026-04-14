#include <linux/gpio/consumer.h>
#include <linux/init.h>
#include <linux/module.h>

#define MY_NAME "gpioctrl"
#define MY_ERR MY_NAME " - Error"

#define IO_LED 21
#define GPIO_OFFSET 512

static struct gpio_desc *led;

static int __init gpioctrl_init(void)
{
	int status = 0;

	led = gpio_to_desc(GPIO_OFFSET + IO_LED);
	if (!led) {
		printk(MY_ERR " getting pin 21.\n");
		return -ENODEV;
	}

	status = gpiod_direction_output(led, 0);
	if (status) {
		printk(MY_ERR " setting pin 21 to OUTPUT.\n");
		return status;
	}

	gpiod_set_value(led, 1);
	printk(MY_NAME " loaded!\n");
	return 0;
}

static void __exit gpioctrl_exit(void)
{
	gpiod_set_value(led, 0);
	printk(MY_NAME " unloaded!\n");
}

module_init(gpioctrl_init);
module_exit(gpioctrl_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Jan Kytka");
MODULE_DESCRIPTION("An example of using GPIOs without the device tree.");
