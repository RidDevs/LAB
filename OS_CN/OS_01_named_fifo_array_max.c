/*
QUESTION:
Using two named pipes (FIFOs) and fork(), demonstrate communication
between a child and parent process. The child sends an integer array
to the parent. The parent sorts the array, finds its maximum element,
and sends the maximum back to the child.
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>

int main(void)
{
    const char *fifo1 = "fifo1";
    const char *fifo2 = "fifo2";
    int fd1, fd2;
    pid_t pid;
    int a[6] = {11, 14, 16, 9, 4, 1};

    if (mkfifo(fifo1, 0666) == -1 && access(fifo1, F_OK) == -1) {
        perror("mkfifo fifo1");
        return 1;
    }
    if (mkfifo(fifo2, 0666) == -1 && access(fifo2, F_OK) == -1) {
        perror("mkfifo fifo2");
        unlink(fifo1);
        return 1;
    }

    pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        int max_value;
        printf("Child: sending array to parent\n");
        fd1 = open(fifo1, O_WRONLY);
        write(fd1, a, sizeof(a));
        close(fd1);

        fd2 = open(fifo2, O_RDONLY);
        read(fd2, &max_value, sizeof(max_value));
        close(fd2);
        printf("Child: maximum value received = %d\n", max_value);
    } else {
        int b[6], max_value;
        fd1 = open(fifo1, O_RDONLY);
        read(fd1, b, sizeof(b));
        close(fd1);

        for (int i = 0; i < 6; i++)
            for (int j = 0; j < 5 - i; j++)
                if (b[j] > b[j + 1]) {
                    int temp = b[j];
                    b[j] = b[j + 1];
                    b[j + 1] = temp;
                }

        max_value = b[5];
        printf("Parent: sorted array = ");
        for (int i = 0; i < 6; i++)
            printf("%d ", b[i]);
        printf("\nParent: maximum = %d\n", max_value);

        fd2 = open(fifo2, O_WRONLY);
        write(fd2, &max_value, sizeof(max_value));
        close(fd2);
        wait(NULL);
    }

    unlink(fifo1);
    unlink(fifo2);
    return 0;
}
