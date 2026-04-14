#include <linux/fs.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/uaccess.h>

#define MY_NAME "rw_cdev"
#define MY_ERR MY_NAME " - Error"

static int major;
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

static int __init hello_cdev_init(void)
{
	major = register_chrdev(0, MY_NAME, &fops);
	if (major < 0) {
		pr_err(MY_ERR " registering chrdev");
		return major;
	}

	pr_info(MY_NAME " loaded, device %d\n", major);
	return 0;
}

static void __exit hello_cdev_exit(void)
{
	unregister_chrdev(major, MY_NAME);
	pr_err(MY_NAME " unloaded!\n");
}

module_init(hello_cdev_init);
module_exit(hello_cdev_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Jan Kytka");
MODULE_DESCRIPTION("An example of registering a character device.");
