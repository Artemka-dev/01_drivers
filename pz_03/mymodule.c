#include <linux/fs.h>
#include <linux/module.h>
#include <linux/printk.h> 


static int device_open(struct inode *inode, struct file *file) {
  printk(KERN_INFO "Trying to open the device\n");
  return 0;
}

static int device_release(struct inode *inode, struct file *file) {
  printk(KERN_INFO "Trying to release the device\n");
  return 0;
}

const struct file_operations fops = {
    .open = device_open,
    .release = device_release
};

unsigned int Major;

int init_module(void) {
  printk(KERN_INFO "Trying to initialize the driver\n");

  Major = register_chrdev(0, "foo", &fops);
  if (Major < 0) {
    printk(KERN_ALERT "Registering char device failed with %d\n", Major);
    return Major;
  }

  pr_info("Successfully initialized the driver\n");
  return 0;
}

void cleanup_module(void) {
  printk(KERN_INFO "Goodbye world 1.\n");
  unregister_chrdev(Major, "foo");
}

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Artem Gorbachev");
MODULE_DESCRIPTION("Simple mymodule description");
MODULE_LICENSE("GPL");
