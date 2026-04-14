#include <linux/fs.h>
#include <linux/init.h>
#include <linux/module.h>

#define MY_NAME "hello_cdev"
#define MY_ERR MY_NAME " - Error"

static int major;

static ssize_t my_read(struct file *f, char __user *buf, size_t len,
		       loff_t *off)
{
	const char *msg = "Hello from device!\n";
	size_t msg_len = strlen(msg);

	pr_info(MY_NAME " read called\n");

	// 1. Check if the user is already at the end of the message
	if (*off >= msg_len)
		return 0;

	// 2. Determine how many bytes we can actually send
	if (len > msg_len - *off)
		len = msg_len - *off;

	// 3. Move data from kernel space to user space
	if (copy_to_user(buf, msg + *off, len))
		return -EFAULT;

	// 4. Update the file position so the next read knows where to start
	*off += len;

	return len;
}


static struct file_operations fops = {
	.read = my_read,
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
	pr_info(MY_NAME " unloaded!\n");
}

module_init(hello_cdev_init);
module_exit(hello_cdev_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Jan Kytka");
MODULE_DESCRIPTION("An example of registering a character device.");
