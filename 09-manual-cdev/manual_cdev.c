#include <linux/cdev.h>
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/module.h>

#define MY_NAME "manual_cdev"
#define MY_ERR MY_NAME " - failed "
// #define STATIC_DEVNR 240

static dev_t dev_nr;
static struct cdev my_cdev;

static ssize_t my_read(struct file *f, char __user *buf, size_t len,
		       loff_t *off)
{
	return 0;
}


static struct file_operations fops = {
	.read = my_read,
};


static int __init hello_cdev_init(void)
{
	int status;

#ifdef STATIC_DEVNR
	dev_nr = STATIC_DEVNR;
	status = register_chrdev_region(dev_nr, MINORMASK + 1, MY_NAME);
#else
	status = alloc_chrdev_region(&dev_nr, 0, MINORMASK + 1, MY_NAME);
#endif

	if (status) {
		pr_err(MY_ERR "to reserve the device number region.\n");
		return status;
	}

	cdev_init(&my_cdev, &fops);
	my_cdev.owner = THIS_MODULE;

	status = cdev_add(&my_cdev, dev_nr, MINORMASK + 1);
	if (status) {
		pr_err(MY_ERR "to add c device.\n");
		goto free_devnr;
	}

	pr_info(MY_NAME " registered chr device %d.%d\n", MAJOR(dev_nr),
		MINOR(dev_nr));
	return 0;

free_devnr:
	unregister_chrdev_region(dev_nr, MINORMASK + 1);
	return status;
}

static void __exit hello_cdev_exit(void)
{
	cdev_del(&my_cdev);
	unregister_chrdev_region(dev_nr, MINORMASK + 1);
	pr_err(MY_NAME " unloaded!\n");
}

module_init(hello_cdev_init);
module_exit(hello_cdev_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Name");
MODULE_DESCRIPTION("An example of registering a character device.");
