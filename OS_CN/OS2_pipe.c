/*
QUESTION:
Write a C program to demonstrate interprocess communication using
an unnamed pipe. The child process writes the string "hello" into
the pipe and the parent process reads and displays it.
*/
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <string.h>

int main(void)
{
    int fd[2];
    pid_t p;
    char message[] = "hello";
    char buffer[10] = {0};

    if (pipe(fd) == -1) {
        perror("pipe");
        return 1;
    }

    p = fork();
    if (p < 0) {
        perror("fork");
        return 1;
    }

    if (p == 0) {
        close(fd[0]);
        printf("\nChild process: writing data to pipe\n");
        write(fd[1], message, strlen(message));
        close(fd[1]);
    } else {
        close(fd[1]);
        read(fd[0], buffer, sizeof(buffer) - 1);
        printf("\nParent process received: %s\n", buffer);
        close(fd[0]);
    }

    return 0;
}
