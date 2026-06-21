#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/device.h>
#include <linux/kdev_t.h>

dev_t dev  = 0;
static struct class *dev_class;

/* Module init */
static int __init my_init(void)
{
	if((alloc_chrdev_region(&dev, 0, 1, "my_dev")) < 0)
	{
		printk(KERN_INFO "Cannot allocate major and minor numbers!\n");
		return -1;
	}

	printk(KERN_INFO "Major = %d Minor = %d\n", MAJOR(dev), MINOR(dev));

	/* Create struct class */
	dev_class = class_create(THIS_MODULE, "my_class");
	if(IS_ERR(dev_class))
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

	printk(KERN_INFO "Kernel module inserted successfully...\n");
	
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
	unregister_chrdev_region(dev, 1);
	printk(KERN_INFO "Kernel module removed successfully...\n");
}

module_init(my_init);
module_exit(my_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Arjun");
MODULE_DESCRIPTION("A simple kernel module demonstrating automatic creation of device files");

