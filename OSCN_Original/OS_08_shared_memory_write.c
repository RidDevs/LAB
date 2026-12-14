/*
QUESTION:
Create a shared memory segment and write user-entered data
into the shared memory using shmget() and shmat().
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/shm.h>

int main()
{
    int x;
    char *ptr, ar[20];

    printf("\n enter data \n");
    scanf("%19s", ar);

    x = shmget(2481102440, 20, IPC_CREAT | 0666);

    if (x != -1) {
        ptr = (char *)shmat(x, NULL, 0);
        strcpy(ptr, ar);
    }

    return 0;
}
