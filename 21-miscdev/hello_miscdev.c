#include <linux/fs.h>
#include <linux/init.h>
#include <linux/miscdevice.h>
#include <linux/module.h>
#include <linux/uaccess.h>

#define MY_NAME "hello_miscdev"
#define MY_ERR MY_NAME " - Error"

static char text[256];

static ssize_t my_read(struct file *fp, char __user *user, size_t len,
		       loff_t *off)
{
	int to_copy;

	to_copy = (len + *off) < sizeof(text) ? len : sizeof(text) - *off;
	pr_info(MY_NAME " want to read %ldB, copying %dB, offset=%lld\n", len,
		to_copy, *off);

	if (*off >= sizeof(text)) {
		return 0;
	}

	int not_copied = copy_to_user(user, &text[*off], to_copy);
	int delta = to_copy - not_copied;
	if (not_copied) {
		pr_warn(MY_NAME " could only copy %dB.\n", delta);
	}

	*off += delta;
	return delta;
}

static ssize_t my_write(struct file *fp, const char __user *user, size_t len,
			loff_t *off)
{
	int to_copy = (len + *off) < sizeof(text) ? len : sizeof(text) - *off;
	pr_info(MY_NAME " want to write %ldB, copying %dB, offset=%lld\n", len,
		to_copy, *off);

	if (*off >= sizeof(text)) {
		return 0;
	}

	int not_copied = copy_from_user(&text[*off], user, to_copy);
	int delta = to_copy - not_copied;
	if (not_copied) {
		pr_warn(MY_NAME " could only copy %dB.\n", delta);
	}

	*off += delta;
	return delta;
}


static struct file_operations fops = {
	.read = my_read,
	.write = my_write,
};

static struct miscdevice my_miscdevice = {
	.fops = &fops,
	.name = "my_miscdev",
	.minor = MISC_DYNAMIC_MINOR,
};

static int __init hello_miscdev_init(void)
{
	int status = misc_register(&my_miscdevice);
	if (status) {
		pr_err(MY_ERR "to register miscdev");
		return status;
	}

	pr_info(MY_NAME " /dev/my_miscdev created, minor = %d\n",
		my_miscdevice.minor);
	return 0;
}

static void __exit hello_miscdev_exit(void)
{
	misc_deregister(&my_miscdevice);
	pr_err(MY_NAME " unloaded!\n");
}

module_init(hello_miscdev_init);
module_exit(hello_miscdev_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("My Name");
MODULE_DESCRIPTION("An example of registering a character device.");
