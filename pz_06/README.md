# Написать PCI-драйвер для чтения мак-адреса от mynet0

```sh
/ # lspci -k
00:01.0 Class 0601: 8086:7000
00:00.0 Class 0600: 8086:1237
00:01.3 Class 0680: 8086:7113
00:03.0 Class 0200: 8086:100e e1000
00:01.1 Class 0101: 8086:7010 ata_piix
00:02.0 Class 0300: 1234:1111
/ # echo "0000:00:03.0" | tee /sys/bus/pci/drivers/e1000/unbind
0000:00:03.0
[   49.713839] tee (58) used greatest stack depth: 13624 bytes left
/ # 
/ # insmod mymodule.ko 
[   67.896044] mymodule: loading out-of-tree module taints kernel.
[   67.897977] PCI драйвер: найдено устройство 8086:100e
[   68.125885] PCI: MAC-адрес устройства: 02:12:34:56:78:9a
[   68.141421] PCI: Сетевой интерфейс успешно инициализирован
```
