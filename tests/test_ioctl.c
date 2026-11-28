#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include "../package/mymod/src/mymod.h"

int main(void)
{
    int fd;
    struct my_stats stats;

    // Open device
    fd = open("/dev/mymod", O_RDWR);

    if (fd < 0) {
        perror("open");
        return 1;
    }

    // Get statistics
    if (ioctl(fd, MY_STATSGET, &stats) < 0) {
        perror("ioctl get");
        close(fd);
        return 1;
    }

    printf("Before clear:\n");
    printf("Opens: %d\n", stats.opens);
    printf("Closes: %d\n", stats.closes);

    // Clear statistics
    if (ioctl(fd, MY_STATSCLR, 0) < 0) {
        perror("ioctl clear");
        close(fd);
        return 1;
    }

    // Get statistics again
    if (ioctl(fd, MY_STATSGET, &stats) < 0) {
        perror("ioctl get");
        close(fd);
        return 1;
    }

    printf("After clear:\n");
    printf("Opens: %d\n", stats.opens);
    printf("Closes: %d\n", stats.closes);

    close(fd);

    return 0;
}
