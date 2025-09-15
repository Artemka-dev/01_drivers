#include <stdio.h>

int main() {
    int fd;
    fd = open("/dev/random");

    char buf[10];
    read(fd, buf, sizeof(buf));

    close(fd);
    return 0;
}
