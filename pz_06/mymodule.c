#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/pci.h>
#include <linux/netdevice.h>
#include <linux/etherdevice.h>

/* --- MAC-адрес для интерфейса --- */
static unsigned char my_mac_addr[ETH_ALEN] = {
    0x02, 0x12, 0x34, 0x56, 0x78, 0x9A
};

/* --- Глобальный указатель на net_device --- */
static struct net_device *my_netdev;

/* --- Прототип функций сетевого интерфейса --- */
static int my_net_open(struct net_device *dev)
{
    pr_info("интерфейс %s открыт\n", dev->name);
    netif_start_queue(dev);
    return 0;
}

static int my_net_stop(struct net_device *dev)
{
    pr_info("интерфейс %s остановлен\n", dev->name);
    netif_stop_queue(dev);
    return 0;
}

static netdev_tx_t my_net_xmit(struct sk_buff *skb, struct net_device *dev)
{
    pr_info("получен пакет на отправку, длина = %u байт\n", skb->len);

    dev_kfree_skb(skb);              // освобождаем пакет
    dev->stats.tx_packets++;          // увеличиваем счётчик пакетов
    dev->stats.tx_bytes += skb->len;  // увеличиваем счётчик байт
    return NETDEV_TX_OK;
}

/* --- Структура net_device_ops --- */
static const struct net_device_ops my_netdev_ops = {
    .ndo_open       = my_net_open,
    .ndo_stop       = my_net_stop,
    .ndo_start_xmit = my_net_xmit,
};

/* --- Настройка интерфейса --- */
static void my_net_setup(struct net_device *dev)
{
    ether_setup(dev);                 // базовая настройка Ethernet
    dev->netdev_ops = &my_netdev_ops;
    dev->flags |= IFF_NOARP;          // отключаем ARP
    eth_hw_addr_set(dev, my_mac_addr); // устанавливаем MAC-адрес
}

/* --- PCI device ID таблица --- */
static const struct pci_device_id my_pci_ids[] = {
    { PCI_DEVICE(0x8086, 0x100e) }, // пример VendorID:DeviceID
    { 0, }
};
MODULE_DEVICE_TABLE(pci, my_pci_ids);

/* --- PCI probe --- */
static int my_pci_probe(struct pci_dev *pdev, const struct pci_device_id *ent)
{
    int ret;

    pr_info("PCI драйвер: найдено устройство %04x:%04x\n", pdev->vendor, pdev->device);

    /* Включаем устройство */
    ret = pci_enable_device(pdev);
    if (ret) {
        pr_err("PCI: Не удалось включить устройство\n");
        return ret;
    }

    /* Инициализация сетевого интерфейса */
    my_netdev = alloc_netdev(0, "mynet%d", NET_NAME_UNKNOWN, my_net_setup);
    if (!my_netdev) {
        pr_err("PCI: Не удалось выделить net_device\n");
        pci_disable_device(pdev);
        return -ENOMEM;
    }

    /* Регистрация интерфейса */
    ret = register_netdev(my_netdev);
    if (ret) {
        pr_err("PCI: Не удалось зарегистрировать net_device\n");
        free_netdev(my_netdev);
        pci_disable_device(pdev);
        return ret;
    }

    /* Сохраняем указатель на net_device для remove */
    pci_set_drvdata(pdev, my_netdev);

    /* Вывод MAC-адреса */
    pr_info("PCI: MAC-адрес устройства: %pM\n", my_netdev->dev_addr);

    pr_info("PCI: Сетевой интерфейс успешно инициализирован\n");
    return 0;
}

/* --- PCI remove --- */
static void my_pci_remove(struct pci_dev *pdev)
{
    struct net_device *dev = pci_get_drvdata(pdev);

    pr_info("PCI драйвер: удаляем устройство %04x:%04x\n", pdev->vendor, pdev->device);

    if (dev) {
        unregister_netdev(dev);
        free_netdev(dev);
    }

    pci_disable_device(pdev);
}

/* --- Структура PCI драйвера --- */
static struct pci_driver my_pci_driver = {
    .name = "my_pci_net",
    .id_table = my_pci_ids,
    .probe = my_pci_probe,
    .remove = my_pci_remove,
};

/* --- Регистрация PCI драйвера --- */
module_pci_driver(my_pci_driver);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Student");
MODULE_DESCRIPTION("PCI драйвер с интеграцией виртуального сетевого интерфейса");
