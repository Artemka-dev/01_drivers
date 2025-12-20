# Взять модуль ядра (mymodule.c) и скомпилировать его

Загрузить модуль в ядро
```sh
/ # insmod mymodule.ko 
[   26.245441] mymodule: loading out-of-tree module taints kernel.
[   26.245441] Hello world! Load module
[   26.245441] insmod (55) used greatest stack depth: 13912 bytes left
/ # rmmod mymodule.ko 
[   36.397633] Hello world! Unload module
/ # 
```

# Лог ядра (dmesg)

```sh
[   26.245441] Hello world! Load module
[   26.245441] insmod (55) used greatest stack depth: 13912 bytes left
[   36.397633] Hello world! Unload module
```
