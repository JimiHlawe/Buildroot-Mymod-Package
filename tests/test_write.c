#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main(void)
{
    int fd;

    // Open device
    fd = open("/dev/mymod", O_WRONLY);

    if (fd < 0) {
        perror("open");
        return 1;
    }

    // Write data to the device
    if (write(fd, "Hello", 5) != 5) {
        printf("Write failed\n");
        close(fd);
        return 1;
    }

    if (write(fd, "World", 5) != 5) {
        printf("Write failed\n");
        close(fd);
        return 1;
    }

    printf("Data written successfully\n");

    close(fd);

    return 0;
}
