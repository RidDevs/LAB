/*
QUESTION:
Access the shared memory segment and display the data
stored in it using shmget() and shmat().
*/
#include <stdio.h>
#include <string.h>
#include <sys/shm.h>

int main()
{
    int x;
    char *ptr, ar[20];

    x = shmget(2481102440, 20, IPC_CREAT | 0666);

    if (x != -1) {
        ptr = (char *)shmat(x, NULL, 0);
        printf("\n %s", ptr);
    }

    return 0;
}
