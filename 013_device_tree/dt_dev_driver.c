#include <linux/module.h>
#include <linux/init.h>
#include <linux/mod_devicetable.h>
#include <linux/platform_device.h>

/* Name all the compatible devices */
static const struct of_device_id my_dev_ids[] = {
    { .compatible = "arjun, mydev" },
    {} /* Empty element indicates end of the list */
};
MODULE_DEVICE_TABLE(of, my_dev_ids);

/* Implement probe() and remove() functions */
static int my_dev_probe(struct platform_device *pdev)
{
    pr_info("my_dev : probe() function is called!\n");
    return 0;
}

static int my_dev_remove(struct platform_device *pdev)
{
    pr_info("my_dev : remove() function is called!\n");
    return 0;
}

/* Bundle compatible devices, probe and remove in driver's struct */
static struct platform_driver my_dev_driver = {
    .probe = my_dev_probe,
    .remove = my_dev_remove,
    .driver = {
        .name = "my_dev_driver",
        .of_match_table = my_dev_ids,
    }
};

/* Register the driver at the OS */
static int __init my_init(void)
{
    pr_info("my_dev : Init function is called!\n");
    return platform_driver_register(&my_dev_driver);
}

static void __exit my_exit(void)
{
    pr_info("my_dev : exit function is called!\n");
    platform_driver_unregister(&my_dev_driver);
}

module_init(my_init);
module_exit(my_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Arjun");
MODULE_DESCRIPTION("A LKM for dt");