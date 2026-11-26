/*
QUESTION:
Open the named pipe (FIFO) at /tmp/abc in read-only mode, receive
the string sent by the writer, and display the received string.
*/
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main(void)
{
    const char *fifo_path = "/tmp/abc";
    char buffer[100] = {0};
    int fd;

    if (mkfifo(fifo_path, 0666) == -1)
        perror("mkfifo (it may already exist)");

    fd = open(fifo_path, O_RDONLY);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    ssize_t n = read(fd, buffer, sizeof(buffer) - 1);
    if (n < 0)
        perror("read");
    else {
        buffer[n] = '\0';
        printf("Received: %s\n", buffer);
    }

    close(fd);
    return 0;
}
