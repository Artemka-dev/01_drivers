#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>

static int __init mymodule_init(void)
{
    printk(KERN_INFO "Hello world! Load module\n");
    return 0;
}

static void __exit mymodule_exit(void)
{
    printk(KERN_INFO "Hello world! Unload module\n");
}

module_init(mymodule_init);
module_exit(mymodule_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Artem Gorbachev");
MODULE_DESCRIPTION("Simple mymodule description");
MODULE_VERSION("1.0");  
