#include<linux/module.h>
#include<linux/init.h>
#include<linux/kernel.h>
static int __init mod_init(void)
{
	printk(KERN_INFO "module_loaded\n");
	return 0;
}
static void __exit mod_exit(void)
{
    printk(KERN_INFO "module_unloaded\n");


}
module_init(mod_init);
module_exit(mod_exit);
MODULE_LICENSE("GPL");



