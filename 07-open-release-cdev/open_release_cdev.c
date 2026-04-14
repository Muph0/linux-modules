#include <linux/fs.h>
#include <linux/init.h>
#include <linux/module.h>

#define MY_NAME "open_release_cdev"
#define MY_ERR MY_NAME " - Error"

static int major;

static int my_open(struct inode *nd, struct file *fp)
{
	pr_info(MY_NAME " - device %d.%d\n", imajor(nd), iminor(nd));

	pr_info(MY_NAME " - fp->f_pos: %lld\n", fp->f_pos);
	pr_info(MY_NAME " - fp->f_mode: 0x%x\n", fp->f_mode);
	pr_info(MY_NAME " - fp->f_flags: 0x%x\n", fp->f_flags);

	return 0;
}
static int my_release(struct inode *inode, struct file *f)
{
	pr_info(MY_NAME " - Closing file.\n");
	return 0;
}

static struct file_operations fops = {
	.open = my_open,
	.release = my_release,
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
	pr_alert(MY_NAME " unloaded!\n");
}

module_init(hello_cdev_init);
module_exit(hello_cdev_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Jan Kytka");
MODULE_DESCRIPTION("An example of registering a character device.");
