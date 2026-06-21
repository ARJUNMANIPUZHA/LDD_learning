#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/device.h>
#include <linux/kdev_t.h>
#include <linux/cdev.h>
#include <linux/err.h>
#include <linux/slab.h>
#include <linux/uaccess.h>

#define mem_size 1024

dev_t dev  = 0;
static struct class *dev_class;
static struct cdev my_cdev;
uint8_t *kernel_buf;

/* Function prototypes */
static int __init my_init(void);
static void __exit my_exit(void);
static int my_open(struct inode *inode, struct file *file);
static int my_release(struct inode *inode, struct file *file);
static ssize_t my_read(struct file *filp, char __user *buf, size_t len,loff_t * off);
static ssize_t my_write(struct file *filp, const char *buf, size_t len, loff_t * off);

static struct file_operations fops = 
{
	.owner = THIS_MODULE,
	.read = my_read,
	.write = my_write,
	.open = my_open,
	.release = my_release,
};

/* This function will be called when we open the device file */
static int my_open(struct inode *inode, struct file *file)
{
	pr_info("Driver open function is called...\n");
	pr_info("Major number : %d Minor number : %d\n", imajor(inode), iminor(inode));
	pr_info("my_cdev - filp->f_pos: %lld\n", file->f_pos);
	pr_info("my_cdev - filp->f_mode: 0x%x\n", file->f_mode);
	pr_info("my_cdev - filp->f_flags: 0x%x\n", file->f_flags);

	return 0;
}

/* This function will be called when we close the device file */
static int my_release(struct inode *inode, struct file *file)
{
	pr_info("Driver release function is called...\n");
	return 0;
}

/* This function will be called when we read the Device file */
static ssize_t my_read(struct file *filp, char __user *buf, size_t len, loff_t *off)
{
        pr_info("Driver Read Function Called...!!!\n");

	/* Copy data from kernel space to user space*/
	if(copy_to_user(buf, kernel_buf, mem_size))
	{
		pr_err("Data read : ERROR!\n");
	}
	pr_info("Data Read : DONE\n");
        return mem_size;
}

/* This function will be called when we write the Device file */
static ssize_t my_write(struct file *filp, const char __user *buf, size_t len, loff_t *off)
{
        pr_info("Driver Write Function Called...!!!\n");

	/* Copy data from user space to kernel space */
	if(copy_from_user(kernel_buf, buf, len))
	{
		pr_err("Data write : ERROR\n");
	}
	pr_info("Data write : Done\n");

	return len;
}

/* Module init */
static int __init my_init(void)
{
	/* Allocating Major and minor numbers */
	if((alloc_chrdev_region(&dev, 0, 1, "my_dev")) < 0)
	{
		pr_err("Cannot allocate major and minor numbers!\n");
		return -1;
	}
	pr_info("Major = %d Minor = %d\n", MAJOR(dev), MINOR(dev));

	/* Create cdev structure */
	cdev_init(&my_cdev, &fops);

	/* Adding character device to the system */
	if((cdev_add(&my_cdev, dev, 1) < 0))
	{
		pr_err("Cannot add the device to the system\n");
		goto r_class;
	}

	/* Create struct class */
	if(IS_ERR(dev_class = class_create(THIS_MODULE, "my_class")))
	{
		pr_err("Cannot create the struct class for device!\n");
		goto r_class;
	}

	/* Creating device */
	if(IS_ERR(device_create(dev_class, NULL, dev, NULL, "my_device")))
	{
		pr_err("Cannot create the device!\n");
		goto r_device;
	}

	/* Creating physical memory */
	if((kernel_buf = kmalloc(mem_size, GFP_KERNEL)) == 0)
	{
		pr_info("Cannot allocate memory in kernel...\n");
		goto r_device;
	}

	strcpy(kernel_buf, "hello world");

	pr_info("Kernel module inserted successfully...\n");

	return 0;

r_device:
	class_destroy(dev_class);

r_class:
	unregister_chrdev_region(dev, 1);
	return -1;

}

/* Module exit */
static void __exit my_exit(void)
{
	device_destroy(dev_class, dev);
	class_destroy(dev_class);
	cdev_del(&my_cdev);
	unregister_chrdev_region(dev, 1);
	pr_info("Kernel module removed successfully...\n");
}

module_init(my_init);
module_exit(my_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Arjun");
MODULE_DESCRIPTION("A simple kernel module demonstrating file operations");

