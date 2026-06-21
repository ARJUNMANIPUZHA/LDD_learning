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
#include <linux/proc_fs.h>

int32_t value = 0;
char my_arr[20] = "proc_demo_array\n";
static int len = 1;

static struct proc_dir_entry *parent;

/* procfs function prototypes */

static int open_proc(struct inode *inode, struct file *file);
static int release_proc(struct inode *inode, struct file *file);
static ssize_t read_proc(struct file *filp, char __user *buffer, size_t length,loff_t * offset);
static ssize_t write_proc(struct file *filp, const char *buff, size_t len, loff_t * off);

/* procfs operation sturcture */
static struct proc_ops proc_fops = {
        .proc_open = open_proc,
        .proc_read = read_proc,
        .proc_write = write_proc,
        .proc_release = release_proc
};

/* This function will be called when we open the procfs file */
static int open_proc(struct inode *inode, struct file *file)
{
    pr_info("proc file opend.....\t");
    return 0;
}

/*  This function will be called when we close the procfs file */
static int release_proc(struct inode *inode, struct file *file)
{
    pr_info("proc file released.....\n");
    return 0;
}

/* This function will be called when we read the procfs file */
static ssize_t read_proc(struct file *filp, char __user *buffer, size_t length,loff_t * offset)
{
    pr_info("proc file read.....\n");
    if(len)
    {
        len=0;
    }
    else
    {
        len=1;
        return 0;
    }

    if( copy_to_user(buffer,my_arr,20) )
    {
        pr_err("Data Send : Err!\n");
    }

    return length;;
}
/* This function will be called when we write the procfs file */
static ssize_t write_proc(struct file *filp, const char *buff, size_t len, loff_t * off)
{
    pr_info("proc file wrote.....\n");

    if( copy_from_user(my_arr,buff,len) )
    {
        pr_err("Data Write : Err!\n");
    }

    return len;
}

/* Module init */
static int __init my_init(void)
{
	/*Create proc directory. It will create a directory under "/proc" */
        parent = proc_mkdir("my_proc",NULL);

        if( parent == NULL )
        {
            pr_info("Error creating proc entry");
	    return -ENOMEM;
        }

        /*Creating Proc entry under "/proc/my_proc/" */
        proc_create("my_proc", 0666, parent, &proc_fops);

	pr_info("Kernel module inserted successfully...\n");

	return 0;
}

/* Module exit */
static void __exit my_exit(void)
{
	proc_remove(parent);
	pr_info("Kernel module removed successfully...\n");
}

module_init(my_init);
module_exit(my_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Arjun");
MODULE_DESCRIPTION("A simple kernel module demonstrating file operations");

