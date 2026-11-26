/*
QUESTION:
Create a named pipe (FIFO) at /tmp/rittam, accept a string from the
user, and write that string into the FIFO.
NOTE: The photograph showed the FIFO opened read-only before write().
That is inconsistent; this version uses O_WRONLY for the writer.
*/
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main(void)
{
    const char *fifo_path = "/tmp/rittam";
    char message[100];
    int fd;

    if (mkfifo(fifo_path, 0666) == -1)
        perror("mkfifo (it may already exist)");

    printf("Enter a string: ");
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
        printf("String written to FIFO.\n");

    close(fd);
    return 0;
}
