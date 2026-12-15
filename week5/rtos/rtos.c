#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/moduleparam.h>
#include <linux/seq_file.h>
#include <linux/uaccess.h>
#include <linux/string.h>
#include <linux/errno.h>
#include <linux/module.h>

static int tasks=4;
module_param(tasks,int, 0444);//Allowed to pass variable while loading the module
MODULE_PARM_DESC(tasks,"no.of rtos tasks to report");//Description of the parameter


static int ticks_hz=100;
module_param(ticks_hz,int,0444);
MODULE_PARM_DESC(ticks_hz,"Scheduler tick rate in hz");


/* READ side: runs when someone reads /proc/rtos */
static int my_show(struct seq_file *m, void *v)
{
    printk(KERN_INFO "hello: my_show called\n");
    seq_printf(m, "tasks: %d\n", tasks);
    seq_printf(m, "ticks in hz: %d\n", ticks_hz);
    return 0;
}


/* Runs at open: tells the box to use my_show */
static int my_open(struct inode *inode, struct file *file)
{
    return single_open(file, my_show, NULL);
}

/* WRITE side: runs when someone writes to /proc/rtos */
static ssize_t my_write(struct file *file, const char __user *ubuf,
                        size_t count, loff_t *ppos)
{
   char buf[32];
   char *name;
   char *value;
   int val;
   char *p;
   int ret;


    printk(KERN_INFO "hello: my_write called, %zu bytes\n", count);

    if (count >= sizeof(buf)||count==0)
         return -EINVAL;        /* never overflow the array */

    if (copy_from_user(buf, ubuf, count)) /* safe copy from user memory */
        return -EFAULT;

    buf[count] = '\0';          /* end of string */

    p = strchr(buf, '\n');                   /* echo adds a newline: remove it */
    if (p)
        *p = '\0';

    p = strchr(buf, '=');                    /* split "name=value" at the '=' */
    if (!p)
        return -EINVAL;
    *p = '\0';
    name = buf;
    value = p + 1;



    ret = kstrtoint(value, 10, &val);         /* text "500" -> number 500 */
    if (ret)
        return ret;
    if (val <= 0)
        return -EINVAL;

if(strcmp(name,"tasks")==0)
	tasks=val;
else if(strcmp(name,"ticks_hz")==0)
	ticks_hz=val;
else
    return -EINVAL;



    return count;                         /* bytes accepted */
}

/* The table: which function handles which action */
static const struct proc_ops my_ops = {
    .proc_open    = my_open,
    .proc_read    = seq_read,
    .proc_write   = my_write,
    .proc_lseek   = seq_lseek,
    .proc_release = single_release,
};

/* Runs at insmod: creates /proc/hello */
static int __init my_init(void)
{
    printk(KERN_INFO "rtos_stats: init called (tasks=%d tick_hz=%d)\n",tasks, ticks_hz);
    if (!proc_create("rtos_stats", 0644, NULL, &my_ops))
        return -ENOMEM;
    return 0;
}

/* Runs at rmmod: removes /proc/hello */
static void __exit my_exit(void)
{
    printk(KERN_INFO "rtos: exit called\n");
    remove_proc_entry("rtos_stats", NULL);
}

module_init(my_init);
module_exit(my_exit);
MODULE_LICENSE("GPL");


