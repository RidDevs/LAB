/*
QUESTION:
Create a named pipe (FIFO) at /tmp/abc. Read a string from the user
and send it through the FIFO using write().
*/
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main(void)
{
    const char *fifo_path = "/tmp/abc";
    char message[100];
    int fd;

    if (mkfifo(fifo_path, 0666) == -1)
        perror("mkfifo (it may already exist)");

    printf("Enter the string: ");
    if (scanf("%99s", message) != 1)
        return 1;

    fd = open(fifo_path, O_WRONLY);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    if (write(fd, message, strlen(message) + 1) < 0)
        perror("write");
    else
        printf("Message sent through FIFO.\n");

    close(fd);
    return 0;
}
