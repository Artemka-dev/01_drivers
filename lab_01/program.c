#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>

#define DEVICE "/dev/foo"

#define HIST_IOCTL_BASE 'h'
#define HIST_GET_SIZE   _IOR(HIST_IOCTL_BASE, 1, int)
#define HIST_GET_DATA   _IOR(HIST_IOCTL_BASE, 2, int *)

int main(void)
{
    int fd;
    int value = 123;
    int read_val;
    int size;
    int hist[100];

    fd = open(DEVICE, O_RDWR);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    for (int i = 0; i < 1000; i++) {
        write(fd, &value, sizeof(int));
        read(fd, &read_val, sizeof(int));
    }

    ioctl(fd, HIST_GET_SIZE, &size);
    ioctl(fd, HIST_GET_DATA, &hist);

    printf("Гистограмма (бин = 50 мкс):\n");
    for (int i = 0; i < size; i++) {
        printf("%4d-%4d мкс: %d\n", i * 50, (i + 1) * 50, hist[i]);
    }

    close(fd);
    return 0;
}
