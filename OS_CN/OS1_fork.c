/*
QUESTION:
Write a C program to demonstrate process creation using fork().
Display a message from both the child process and the parent process.
*/
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(void)
{
    pid_t p = fork();

    if (p < 0) {
        perror("fork");
        return 1;
    }

    if (p == 0)
        printf("\nChild process\n");
    else
        printf("\nParent process\n");

    return 0;
}
