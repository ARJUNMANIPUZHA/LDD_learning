#include <linux/kthread.h>
#include <linux/sched.h>
#include <linux/delay.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/device.h>


/* Global variables for the threads */
static struct task_struct *kthread_1;
static struct task_struct *kthread_2;
static int t1 = 1, t2 = 2;

/* Function which is executed by the threads */
int thread_function(void *thread_number)
{
    unsigned int i = 0;
    int t_nr = *(int*)thread_number;

    while(!kthread_should_stop())
    {
        pr_info("kthread - Thread %d is executed! Counter value : %d\n", t_nr, i++);
        msleep(t_nr * 1000);
    }

    pr_info("kthread - Thread %d finished execution!\n", t_nr);
    return 0;
}

/* module init function */
static int __init my_init(void)
{
    pr_info("kthread - Init threads\n");

    /* Thread 1 */
    kthread_1 = kthread_create(thread_function, &t1, "kthread_1");
    if(kthread_1 != NULL)
    {
        /* start the thread */
        wake_up_process(kthread_1);
        pr_info("kthread - thread 1 was created and is running now!\n");
    }
    else
    {
        pr_info("kthread - Thread 1 could not be created!\n");
        return -1;
    }

    /* Thread 2 */
    kthread_2 = kthread_create(thread_function, &t2, "kthread_2");
    if(kthread_2 != NULL)
    {
        /* start the thread */
        wake_up_process(kthread_2);
        pr_info("kthread - thread 2 was created and is running now!\n");
    }
    else
    {
        pr_info("kthread - Thread 2 could not be created!\n");
        return -1;
    }
    pr_info("kthread - Both threads are running now!\n");

    return 0;
}

/* module exit function */
static void __exit my_exit(void)
{
    pr_info("kthread - stop both threads!\n");
    kthread_stop(kthread_1);
    kthread_stop(kthread_2);
}

module_init(my_init);
module_exit(my_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("ARJUN");
MODULE_DESCRIPTION("A simple module for demonstrating kthread");