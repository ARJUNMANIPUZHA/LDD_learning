#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>

dev_t dev  = 0;

/* Module init */
static int __init my_init(void)
{
	if((alloc_chrdev_region(&dev, 0, 1, "my_dev")) < 0)
	{
		printk(KERN_INFO "Cannot allocate major and minor numbers!\n");
		return -1;
	}

	printk(KERN_INFO "Major = %d Minor = %d\n", MAJOR(dev), MINOR(dev));
	printk(KERN_INFO "Kernel module inserted successfully...\n");

	return 0;
}

/* Module exit */
static void __exit my_exit(void)
{
	unregister_chrdev_region(dev, 1);
	printk(KERN_INFO "Kernel module removed successfully...\n");
}

module_init(my_init);
module_exit(my_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Arjun");
MODULE_DESCRIPTION("A simple kernel module demonstrating manual creation of device files");

