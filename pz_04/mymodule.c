#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/ioctl.h>

#define DEVICE_NAME "foodrv"
#define CLASS_NAME  "fooclass"
#define BUFFER_SIZE 256

static char device_buffer[BUFFER_SIZE];
static size_t buffer_size = 0;

#define IOCTL_MAGIC 'k'
#define IOCTL_CLEAR_BUFFER _IO(IOCTL_MAGIC, 0)
#define IOCTL_HAS_DATA     _IOR(IOCTL_MAGIC, 1, int)

static dev_t dev_number;
static struct cdev my_cdev;
static struct class *my_class;

// open
static int drv_open(struct inode *inode, struct file *file) {
  pr_info("устройство открыто\n");
  return 0;
}

// release
static int drv_release(struct inode *inode, struct file *file) {
  pr_info("устройство закрыто\n");
  return 0;
}

// read
static ssize_t drv_read(struct file *file, char __user *buf, size_t len, loff_t *offset)
{
    if (*offset >= buffer_size)
        return 0;

    if (len > buffer_size - *offset)
        len = buffer_size - *offset;

    if (copy_to_user(buf, device_buffer + *offset, len))
        return -EFAULT;

    *offset += len;
    return len;
}

// write
static ssize_t drv_write(struct file *file, const char __user *buf, size_t len, loff_t *offset)
{
    if (len > BUFFER_SIZE)
        len = BUFFER_SIZE;

    if (copy_from_user(device_buffer, buf, len))
        return -EFAULT;

    buffer_size = len;
    pr_info("запись в буфер (%d байт)\n", buffer_size);
    return len;
}

// ioctl
static long drv_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
    int has_data;

    switch (cmd) {
    case IOCTL_CLEAR_BUFFER:
        buffer_size = 0;
        memset(device_buffer, 0, BUFFER_SIZE);
        pr_info("буфер очищен\n");
        break;

    case IOCTL_HAS_DATA:
        has_data = (buffer_size > 0);
        if (copy_to_user((int __user *)arg, &has_data, sizeof(int)))
            return -EFAULT;
        break;

    default:
        return -EINVAL;
    }

    return 0;
}


static struct file_operations fops = {
    .owner = THIS_MODULE,
    .open = drv_open,
    .release = drv_release,
    .read = drv_read,
    .write = drv_write,
    .unlocked_ioctl = drv_ioctl,
};

static int __init my_init(void)
{
    alloc_chrdev_region(&dev_number, 0, 1, DEVICE_NAME);

    cdev_init(&my_cdev, &fops);
    cdev_add(&my_cdev, dev_number, 1);

    my_class = class_create(CLASS_NAME);
    device_create(my_class, NULL, dev_number, NULL, DEVICE_NAME);

    printk(KERN_INFO "устройство загружено\n");
    return 0;
}

static void __exit my_exit(void)
{
    device_destroy(my_class, dev_number);
    class_destroy(my_class);
    cdev_del(&my_cdev);
    unregister_chrdev_region(dev_number, 1);

    printk(KERN_INFO "устройство выгружено\n");
}

module_init(my_init);
module_exit(my_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Student");
MODULE_DESCRIPTION("Simple char driver with buffer and ioctl");
