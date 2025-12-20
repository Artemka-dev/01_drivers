#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/netdevice.h>
#include <linux/etherdevice.h>

static unsigned char my_mac_addr[ETH_ALEN] = {
    0x02, 0x12, 0x34, 0x56, 0x78, 0x9A
};

static int my_net_open(struct net_device *dev)
{
    pr_info("сетевой интерфейс %s открыт\n", dev->name);
    netif_start_queue(dev);
    return 0;
}

static int my_net_stop(struct net_device *dev)
{
    pr_info("сетевой интерфейс %s остановлен\n", dev->name);
    netif_stop_queue(dev);
    return 0;
}

static netdev_tx_t my_net_xmit(struct sk_buff *skb, struct net_device *dev)
{
    pr_info("получен пакет на отправку, длина = %u байт\n", skb->len);

    /* Освобождаем пакет */
    dev_kfree_skb(skb);

    /* Увеличиваем статистику */
    dev->stats.tx_packets++;
    dev->stats.tx_bytes += skb->len;

    return NETDEV_TX_OK;
}

static const struct net_device_ops my_netdev_ops = {
    .ndo_open       = my_net_open,
    .ndo_stop       = my_net_stop,
    .ndo_start_xmit = my_net_xmit,
};

static void my_net_setup(struct net_device *dev)
{
    ether_setup(dev);

    dev->netdev_ops = &my_netdev_ops;
    dev->flags |= IFF_NOARP;
    dev->features |= NETIF_F_HW_CSUM;

    // memcpy(dev->dev_addr, my_mac_addr, ETH_ALEN);
    eth_hw_addr_set(dev, my_mac_addr);
}

static struct net_device *my_netdev;

static int __init my_net_init(void)
{
    int ret;

    my_netdev = alloc_netdev(0, "mynet%d", NET_NAME_UNKNOWN, my_net_setup);
    if (!my_netdev)
        return -ENOMEM;

    ret = register_netdev(my_netdev);
    if (ret) {
        free_netdev(my_netdev);
        return ret;
    }

    pr_info("сетевой драйвер загружен\n");
    return 0;
}

static void __exit my_net_exit(void)
{
    unregister_netdev(my_netdev);
    free_netdev(my_netdev);
    pr_info("сетевой драйвер выгружен\n");
}

module_init(my_net_init);
module_exit(my_net_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Student");
MODULE_DESCRIPTION("Simple char driver with buffer and ioctl");
