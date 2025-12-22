#include <linux/module.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/ktime.h>

#define DEVICE_NAME "foo"
#define CLASS_NAME  "fooclass"

/* ===== параметры гистограммы ===== */

#define BIN_US      50          /* 50 микросекунд */
#define MAX_BINS    100         /* до 5000 мкс */

/* ===== ioctl команды ===== */

#define HIST_IOCTL_BASE     'h'
#define HIST_GET_SIZE       _IOR(HIST_IOCTL_BASE, 1, int)
#define HIST_GET_DATA       _IOR(HIST_IOCTL_BASE, 2, int *)

/* ===== глобальные данные ===== */

static int stored_value;
static ktime_t write_time;

static int histogram[MAX_BINS];

static dev_t dev_num;
static struct cdev cdev;
static struct class *cls;

/* ===== open / close ===== */

static int hist_open(struct inode *inode, struct file *file)
{
    pr_info("hist_char: open\n");
    return 0;
}

static int hist_release(struct inode *inode, struct file *file)
{
    pr_info("hist_char: close\n");
    return 0;
}

/* ===== write ===== */

static ssize_t hist_write(struct file *file, const char __user *buf, size_t len, loff_t *off)
{
    if (len != sizeof(int))
        return -EINVAL;

    if (copy_from_user(&stored_value, buf, sizeof(int)))
        return -EFAULT;

    write_time = ktime_get();
    pr_info("hist_char: write\n");
    return sizeof(int);
}

/* ===== read ===== */

static ssize_t hist_read(struct file *file, char __user *buf, size_t len, loff_t *off)
{
    ktime_t read_time;
    s64 delta_us;
    int bin;

    if (len != sizeof(int))
        return -EINVAL;

    read_time = ktime_get();
    delta_us = ktime_us_delta(read_time, write_time);

    bin = delta_us / BIN_US;
    if (bin >= MAX_BINS)
        bin = MAX_BINS - 1;

    histogram[bin]++;

    if (copy_to_user(buf, &stored_value, sizeof(int)))
        return -EFAULT;

    pr_info("hist_char: read\n");
    return sizeof(int);
}

/* ===== ioctl ===== */

static long hist_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
    switch (cmd) {
    case HIST_GET_SIZE:
        pr_info("hist_char[ioctl]: hist get size\n");
        if (copy_to_user((int __user *)arg, (int[]){MAX_BINS}, sizeof(int)))
            return -EFAULT;
        return 0;

    case HIST_GET_DATA:
        pr_info("hist_char[ioctl]: hist get data\n");
        if (copy_to_user((int __user *)arg, histogram, sizeof(histogram)))
            return -EFAULT;
        return 0;

    default:
        return -EINVAL;
    }
}

/* ===== file operations ===== */

static const struct file_operations fops = {
    .owner          = THIS_MODULE,
    .open           = hist_open,
    .release        = hist_release,
    .read           = hist_read,
    .write          = hist_write,
    .unlocked_ioctl = hist_ioctl,
};

/* ===== module init / exit ===== */

static int __init hist_init(void)
{
    int ret;

    ret = alloc_chrdev_region(&dev_num, 0, 1, DEVICE_NAME);
    if (ret)
        return ret;

    cdev_init(&cdev, &fops);
    cdev_add(&cdev, dev_num, 1);

    cls = class_create(CLASS_NAME);
    device_create(cls, NULL, dev_num, NULL, DEVICE_NAME);

    memset(histogram, 0, sizeof(histogram));

    pr_info("hist_char: загружен\n");
    return 0;
}

static void __exit hist_exit(void)
{
    device_destroy(cls, dev_num);
    class_destroy(cls);
    cdev_del(&cdev);
    unregister_chrdev_region(dev_num, 1);

    pr_info("hist_char: выгружен\n");
}

module_init(hist_init);
module_exit(hist_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Artem Gorbachev");
MODULE_DESCRIPTION("Символьный драйвер с гистограммой времени");
