/*
QUESTION:
Write a C program to demonstrate process synchronization using
fork() and wait(). The parent process should wait for the child
process to finish before continuing.
*/
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void)
{
    pid_t p = fork();

    if (p < 0) {
        perror("fork");
        return 1;
    }

    if (p == 0) {
        printf("\nChild process is executing\n");
        sleep(1);
        printf("Child process is finished\n");
    } else {
        wait(NULL);
        printf("\nParent process: child has finished\n");
    }

    return 0;
}
