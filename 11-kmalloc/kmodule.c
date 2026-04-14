#include <linux/cdev.h>
#include <linux/fs.h>
#include <linux/gfp_types.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/slab.h>

#define MY_NAME "kmalloc_example"
#define MY_ERR MY_NAME " - failed "

#define FILESIZE 64

static dev_t dev_nr;
static struct cdev my_cdev;
static struct class *my_class;

static int my_open(struct inode *nd, struct file *fp)
{
	fp->private_data = kmalloc(FILESIZE, GFP_KERNEL);
	if (!fp->private_data) {
		pr_err(MY_ERR " to allocate private data.");
		return -ENOMEM;
	}


	return 0;
}
static int my_release(struct inode *inode, struct file *fp)
{
	kfree(fp->private_data);
	return 0;
}

static ssize_t my_read(struct file *fp, char __user *user, size_t len,
		       loff_t *off)
{
	char *text = fp->private_data;
	int to_copy;

	to_copy = (len + *off) < FILESIZE ? len : FILESIZE - *off;
	pr_info(MY_NAME " want to read %ldB, copying %dB, offset=%lld\n", len,
		to_copy, *off);

	if (*off >= FILESIZE) {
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
	char *text = fp->private_data;
	int to_copy = (len + *off) < FILESIZE ? len : FILESIZE - *off;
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
	.open = my_open,
	.release = my_release,
	.read = my_read,
	.write = my_write,
	.llseek = default_llseek,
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


	my_class = class_create("my_class");
	if (my_class == NULL) {
		status = ENOMEM;
		pr_err(MY_ERR "to create \"my_class\"");
		goto delete_cdev;
	}

	if (!device_create(my_class, NULL, dev_nr, NULL, "hello%d", 0)) {
		pr_err(MY_ERR "to create device \"hello%d\"", 0);
		status = ENOMEM;
		goto delete_class;
	}

	pr_info(MY_NAME " created device under /sys/class/my_class/hello0\n");

	return 0;
delete_class:
	class_unregister(my_class);
	class_destroy(my_class);
delete_cdev:
	cdev_del(&my_cdev);
free_devnr:
	unregister_chrdev_region(dev_nr, MINORMASK + 1);
	return status;
}

static void __exit hello_cdev_exit(void)
{
	device_destroy(my_class, dev_nr);
	class_unregister(my_class);
	class_destroy(my_class);
	cdev_del(&my_cdev);
	unregister_chrdev_region(dev_nr, MINORMASK + 1);
	pr_err(MY_NAME " unloaded!\n");
}

module_init(hello_cdev_init);
module_exit(hello_cdev_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Name");
MODULE_DESCRIPTION("An example of registering a character device.");
