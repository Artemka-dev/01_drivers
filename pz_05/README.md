# Написать сетевой драйвер (mymodule.c)

```sh
[13582.185267] сетевой драйвер загружен
root@ubuntu-localhost:/home/artem/modules# lsmod | grep mymodule
mymodule               12288  0
root@ubuntu-localhost:/home/artem/modules# ip link show
1: lo: <LOOPBACK,UP,LOWER_UP> mtu 65536 qdisc noqueue state UNKNOWN mode DEFAULT group default qlen 1000
    link/loopback 00:00:00:00:00:00 brd 00:00:00:00:00:00
2: enp0s3: <BROADCAST,MULTICAST,UP,LOWER_UP> mtu 1500 qdisc fq_codel state UP mode DEFAULT group default qlen 1000
    link/ether 08:00:27:28:f2:32 brd ff:ff:ff:ff:ff:ff
3: mynet0: <BROADCAST,MULTICAST,NOARP> mtu 1500 qdisc noop state DOWN mode DEFAULT group default qlen 1000
    link/ether 02:12:34:56:78:9a brd ff:ff:ff:ff:ff:ff
root@ubuntu-localhost:/home/artem/modules#
```

```ip link set mynet0 up``` - поднимаем mynet0
```ping -I mynet0 8.8.8.8 -c 1``` - шлем 1 пакет с помощью ping через наш сетевой интерфейс

# Результаты

```sh
[13735.857067] получен пакет на отправку, длина = 98 байт
[13776.525442] сетевой интерфейс mynet0 остановлен
[13785.941804] сетевой драйвер выгружен
```
