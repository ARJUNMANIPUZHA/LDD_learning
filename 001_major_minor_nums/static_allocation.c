#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>

/* Creating the dev with custom major and minor number */
dev_t dev = MKDEV(235, 0);

/* Module init */
static int __init my_init(void)
{
	register_chrdev_region(dev, 1, "my_dev");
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
MODULE_DESCRIPTION("A simple kernel module demonstrating major and minor numbers");

