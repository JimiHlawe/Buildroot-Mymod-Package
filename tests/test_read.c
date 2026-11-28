#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main(void)
{
    int fd;
    int n;
    char buffer[6];

    // Open device
    fd = open("/dev/mymod", O_RDONLY);

    if (fd < 0) {
        perror("open");
        return 1;
    }

    // Read data from the device
    while ((n = read(fd, buffer, 5)) > 0) {
        buffer[n] = '\0';
        printf("Read: %s\n", buffer);
    }

    if (n < 0) {
        perror("read");
        close(fd);
        return 1;
    }

    close(fd);

    return 0;
}
