### Исходники ядра

```shell
git clone https://git.kernel.org/pub/scm/linux/kernel/git/torvalds/linux.git
cd linux
```
Выбрал версию:
```shell
git checkout v6.8
```

---

### Создал директорию для драйвера

Добавил собственную папку внутри ethernet-драйверов:
```shell
drivers/net/ethernet/mydriver/
```
Положил туда файл:
```shell
pci_net_driver.c
```

---

### Добавил Makefile для сборки драйвера

В папку mydriver положил:
```shell
obj-$(CONFIG_MYDRIVER) += pci_net_driver.o
```

---

### Создал Kconfig для отображения пункта в menuconfig
```shell
drivers/net/ethernet/mydriver/Kconfig
```
Содержимое:
```shell
config MYDRIVER
        tristate "My PCI Network Driver"
        depends on PCI
        help
          Простой учебный PCI сетевой драйвер.
          Реализует probe/remove, чтение MAC-адреса
          и заглушку передачи пакетов.
```

---

### Подключил пункт в общий Kconfig

В конец файла:
```shell
drivers/net/ethernet/Kconfig
```
добавил:
```shell
source "drivers/net/ethernet/mydriver/Kconfig"
```
Теперь драйвер появился в make menuconfig.

---

### Добавил модуль в общий Makefile ethernet-драйверов

В файл:
```shell
drivers/net/ethernet/Makefile
```
добавлено:
```shell
obj-$(CONFIG_MYDRIVER) += mydriver/
```

---

### Проверил, что опция появилась в menuconfig
```shell
make menuconfig
```
Пункт:
```shell
Device Drivers → Network device support → Ethernet driver support → My PCI Network Driver
```
стал виден.

### Создание патча

Добавил новые файлы:
```shell
git add drivers/net/ethernet/mydriver/
git add drivers/net/ethernet/Kconfig
git add drivers/net/ethernet/Makefile
```
Закоммитил:
```shell
git commit -s -m "add pci network demo driver"
```

---

### 9. Создал патч
```shell
git format-patch -1
```

Получился файл вида:
```shell
0001-add-PCI-network-demo-driver.patch
```
