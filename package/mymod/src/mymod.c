
#include <linux/module.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/err.h>
#include <linux/uaccess.h>
#include "mymod.h"

#define BUFFER_SIZE 1024

// Device number
static dev_t dev_num;
static struct cdev my_cdev;
static struct class *my_class;

// Private data
struct my_data {
    struct my_stats stats;
    char buffer[BUFFER_SIZE];
    size_t size;
};

static struct my_data device_data;

// Called when opening the device
static int my_open(struct inode *inode, struct file *filp)
{
    filp->private_data = &device_data;

    device_data.stats.opens++;

    printk(KERN_INFO "Open count: %d\n",
           device_data.stats.opens);

    return 0;
}

// Called when closing the device
static int my_release(struct inode *inode, struct file *filp)
{
    struct my_data *data = filp->private_data;

    data->stats.closes++;

    printk(KERN_INFO "Close count: %d\n",
           data->stats.closes);

    return 0;
}

// Read from the device
static ssize_t my_read(struct file *filp, char __user *buff,
                       size_t count, loff_t *offp)
{
    struct my_data *data = filp->private_data;

    if (*offp < 0)
        return -EINVAL;

    // Check end of data
    if (*offp >= data->size)
        return 0;

    // Check available data
    if (count > data->size - *offp)
        count = data->size - *offp;

    // Copy data to user space
    if (copy_to_user(buff, data->buffer + *offp, count))
        return -EFAULT;

    // Update offset
    *offp += count;

    return count;
}

// Write to the device
static ssize_t my_write(struct file *filp,
                        const char __user *buff,
                        size_t count, loff_t *offp)
{
    struct my_data *data = filp->private_data;

    if (*offp < 0)
        return -EINVAL;

    if (count == 0)
        return 0;

    // Check buffer space
    if (*offp >= BUFFER_SIZE)
        return -ENOSPC;

    if (count > BUFFER_SIZE - *offp)
        count = BUFFER_SIZE - *offp;

    // Copy data from user space
    if (copy_from_user(data->buffer + *offp, buff, count))
        return -EFAULT;

    // Update offset
    *offp += count;

    // Update data size
    if (*offp > data->size)
        data->size = *offp;

    return count;
}

// IOCTL commands
static long my_ioctl(struct file *filp,
                     unsigned int cmd,
                     unsigned long arg)
{
    struct my_data *data = filp->private_data;

    switch (cmd) {

    case MY_STATSGET:

        if (copy_to_user((void __user *)arg,
                         &data->stats,
                         sizeof(struct my_stats)))
            return -EFAULT;

        return 0;

    case MY_STATSCLR:

        data->stats.opens = 0;
        data->stats.closes = 0;

        return 0;

    default:
        return -EINVAL;
    }
}

// Device operations
static const struct file_operations my_fops = {
    .owner = THIS_MODULE,
    .open = my_open,
    .release = my_release,
    .read = my_read,
    .write = my_write,
    .unlocked_ioctl = my_ioctl,
};

static int __init mymod_init(void)
{
    int ret;
    struct device *my_device;

    // Allocate device number
    ret = alloc_chrdev_region(&dev_num, 0, 1, "mymod");
    if (ret < 0)
        return ret;

    // Register cdev
    cdev_init(&my_cdev, &my_fops);

    ret = cdev_add(&my_cdev, dev_num, 1);
    if (ret < 0) {
        unregister_chrdev_region(dev_num, 1);
        return ret;
    }

    // Create class
    my_class = class_create("mymod_class");

    if (IS_ERR(my_class)) {
        ret = PTR_ERR(my_class);
        cdev_del(&my_cdev);
        unregister_chrdev_region(dev_num, 1);
        return ret;
    }

    // Create device
    my_device = device_create(my_class, NULL,
                              dev_num, NULL, "mymod");

    if (IS_ERR(my_device)) {
        ret = PTR_ERR(my_device);
        class_destroy(my_class);
        cdev_del(&my_cdev);
        unregister_chrdev_region(dev_num, 1);
        return ret;
    }

    printk(KERN_INFO "Hello World\n");
    printk(KERN_INFO "Major: %d\n", MAJOR(dev_num));

    return 0;
}

static void __exit mymod_exit(void)
{
    device_destroy(my_class, dev_num);
    class_destroy(my_class);

    cdev_del(&my_cdev);
    unregister_chrdev_region(dev_num, 1);

    printk(KERN_INFO "Bye Bye World\n");
}

module_init(mymod_init);
module_exit(mymod_exit);

MODULE_LICENSE("GPL");
