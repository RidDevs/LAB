#include<stdio.h>
#include<string.h>
#include<sys/shm.h>
int main()
{
    int x;

    char *ptr;
    char ar[]="hello world";

    x=shmget(2481102440, 15 , IPC_CREAT | 0666);

    if (x!=-1)
    {
        ptr=(void *)shmat(x,NULL, 0);
        strcpy(ptr, ar);
    }



    return 0;
}