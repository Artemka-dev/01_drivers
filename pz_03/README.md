# Написать символьный драйвер (mymodule.c) и скомпилировать его

```make clean && make all```

# Загрузить в модуль и посмотреть major_number у зарегистрированного устройства

```ls -k /proc/devices | grep foo```

```sh
artem@ubuntu-localhost:~/modules$ cat /proc/devices | grep foo
240 foo
```

# Создать устройство в /dev с этим major_number

```sudo mknod /dev/foo c 240 0```

# Запустить program.c

```sh
[ 4308.887270] Successfully initialized the driver
[ 4464.783484] Trying to open the device
[ 4464.783632] Trying to release the device
[ 4540.062422] Trying to open the device
[ 4540.062525] Trying to release the device
```
