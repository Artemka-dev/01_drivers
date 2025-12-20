#include <stdio.h>      // printf, perror
#include <stdlib.h>     // exit
#include <fcntl.h>      // open
#include <unistd.h>     // read, write, close
#include <string.h>     // strlen, memset
#include <sys/ioctl.h>  // ioctl


#define IOCTL_MAGIC 'k'
#define IOCTL_CLEAR_BUFFER _IO(IOCTL_MAGIC, 0)
#define IOCTL_HAS_DATA     _IOR(IOCTL_MAGIC, 1, int)

int main(void)
{
    int fd;                     // файловый дескриптор устройства
    char write_buf[] = "Привет из пользовательского пространства!";
    char read_buf[256];          // буфер для чтения
    int has_data = 0;            // флаг наличия данных в драйвере

    printf("Открытие файла устройства /dev/foodrv...\n");

    /* Открываем файл устройства */
    fd = open("/dev/foodrv", O_RDWR);
    if (fd < 0) {
        perror("Ошибка открытия устройства");
        return 1;
    }

    printf("Устройство успешно открыто.\n\n");

    /* ===== Запись данных в драйвер ===== */
    printf("Запись данных в устройство...\n");
    write(fd, write_buf, strlen(write_buf));
    printf("Записано: \"%s\"\n\n", write_buf);

    /* ===== Проверка наличия данных через ioctl ===== */
    printf("Проверка наличия данных в буфере драйвера...\n");
    ioctl(fd, IOCTL_HAS_DATA, &has_data);
    printf("Данные в буфере: %s\n\n", has_data ? "ЕСТЬ" : "НЕТ");

    /* ===== Чтение данных из драйвера ===== */
    printf("Чтение данных из устройства...\n");
    memset(read_buf, 0, sizeof(read_buf));
    read(fd, read_buf, sizeof(read_buf));
    printf("Прочитано: \"%s\"\n\n", read_buf);

    /* ===== Очистка буфера драйвера через ioctl ===== */
    printf("Очистка буфера драйвера...\n");
    ioctl(fd, IOCTL_CLEAR_BUFFER);
    printf("Буфер очищен.\n\n");

    /* ===== Повторная проверка ===== */
    printf("Повторная проверка наличия данных...\n");
    ioctl(fd, IOCTL_HAS_DATA, &has_data);
    printf("Данные в буфере: %s\n\n", has_data ? "ЕСТЬ" : "НЕТ");

    /* Закрываем файл устройства */
    close(fd);
    printf("Устройство закрыто. Завершение программы.\n");

    return 0;
}
