/*
QUESTION:
Using two named pipes (FIFO), send an array from child to parent.
Find the largest element in the parent and send it back to child.
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main()
{
    int i, f, nums[6], l;
    
    char *fifo1 = "fifo1", *fifo2 = "fifo2";

    mkfifo(fifo1, 0666);
    mkfifo(fifo2, 0666);

    for (i = 0; i < 6; i++)
        nums[i] = rand() % 100;

    printf("The array is \n");
    for (i = 0; i < 6; i++)
        printf("%d ", nums[i]);
    printf("\n");

    f = fork();

    if (f == 0) {
        int fd1w = open(fifo1, O_WRONLY);
        int fd2r = open(fifo2, O_RDONLY);

        write(fd1w, nums, 24);
        printf("Sending the array to parent\n");
        read(fd2r, &l, 4);
        printf("The largest element is %d\n", l);

        close(fd1w);
        close(fd2r);
    } else {
        int fd1r = open(fifo1, O_RDONLY);
        int fd2w = open(fifo2, O_WRONLY);
        int arr[6];

        printf("This is the parent\n");
        read(fd1r, arr, 24);

        l = arr[0];
        for (i = 0; i < 6; i++)
            if (arr[i] > l)
                l = arr[i];

        printf("The largest element found in parent %d\n", l);
        write(fd2w, &l, 4);

        close(fd1r);
        close(fd2w);
    }

    return 0;
}
