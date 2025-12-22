#include <linux/module.h>
#include <linux/pci.h>
#include <linux/netdevice.h>
#include <linux/etherdevice.h>
#include <linux/sysfs.h>
#include <linux/ioport.h>

#define DRV_NAME "my_pci_net"

/* ================= PCI ID ================= */

static const struct pci_device_id my_pci_ids[] = {
    { PCI_DEVICE(0x8086, 0x100e) },
    { 0, }
};
MODULE_DEVICE_TABLE(pci, my_pci_ids);

/* ============== sysfs attribute ============== */

static ssize_t io_base_show(struct device *dev, struct device_attribute *attr, char *buf)
{
    struct pci_dev *pdev = to_pci_dev(dev);
    int bar;

    for (bar = 0; bar < PCI_STD_NUM_BARS; bar++) {
        unsigned long flags = pci_resource_flags(pdev, bar);

        if (flags & IORESOURCE_IO) {
            resource_size_t start = pci_resource_start(pdev, bar);

            return sprintf(buf,
                "BAR%d IO base: 0x%lx\n",
                bar, (unsigned long)start);
        }
    }

    return sprintf(buf, "IO BAR не найден\n");
}

static DEVICE_ATTR_RO(io_base);

/* ============== netdev ops ============== */

static int my_open(struct net_device *dev)
{
    netif_start_queue(dev);
    pr_info("%s: интерфейс открыт\n", dev->name);
    return 0;
}

static int my_stop(struct net_device *dev)
{
    netif_stop_queue(dev);
    pr_info("%s: интерфейс остановлен\n", dev->name);
    return 0;
}

static netdev_tx_t my_xmit(struct sk_buff *skb, struct net_device *dev)
{
    pr_info("%s: получен пакет, длина=%u байт\n", dev->name, skb->len);
    dev_kfree_skb(skb);
    return NETDEV_TX_OK;
}

static const struct net_device_ops my_netdev_ops = {
    .ndo_open       = my_open,
    .ndo_stop       = my_stop,
    .ndo_start_xmit = my_xmit,
};

/* ============== PCI probe/remove ============== */

static int my_pci_probe(struct pci_dev *pdev,
                        const struct pci_device_id *id)
{
    struct net_device *netdev;
    int err;

    err = pci_enable_device(pdev);
    if (err)
        return err;

    netdev = alloc_etherdev(0);
    if (!netdev)
        return -ENOMEM;

    netdev->netdev_ops = &my_netdev_ops;
    eth_hw_addr_random(netdev);

    err = register_netdev(netdev);
    if (err) {
        free_netdev(netdev);
        return err;
    }

    pci_set_drvdata(pdev, netdev);

    /* создаём sysfs-атрибут */
    err = device_create_file(&pdev->dev, &dev_attr_io_base);
    if (err)
        pr_warn("Не удалось создать sysfs атрибут io_base\n");

    pr_info("my_pci_net: создан интерфейс %s с MAC %pM\n", netdev->name, netdev->dev_addr);

    return 0;
}

static void my_pci_remove(struct pci_dev *pdev)
{
    struct net_device *netdev = pci_get_drvdata(pdev);

    device_remove_file(&pdev->dev, &dev_attr_io_base);

    unregister_netdev(netdev);
    free_netdev(netdev);

    pr_info("my_pci_net: устройство удалено\n");
}

/* ============== PCI driver ============== */

static struct pci_driver my_pci_driver = {
    .name     = DRV_NAME,
    .id_table = my_pci_ids,
    .probe    = my_pci_probe,
    .remove   = my_pci_remove,
};

module_pci_driver(my_pci_driver);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Artem Gorbachev");
MODULE_DESCRIPTION("Учебный PCI сетевой драйвер с sysfs атрибутом IO BAR");
