/*
QUESTION:
Create three threads using pthread_create(). Each thread prints
a message and modifies the global variable p.
*/
#include <stdio.h>
#include <pthread.h>
#include <sys/wait.h>
#include <unistd.h>

int p = 10;

void *th1()
{
    printf("\n HELLO T1");
    p = p + 10;
}

void *th2()
{
    printf("\n HELLO T2");
    p = p - 1;
}

void *th3()
{
    printf("\n HELLO T3");
    p = p * 2;
}

int main()
{
    pthread_t ar[3];

    pthread_create(&ar[0], NULL, (void *)&th1, NULL);
    pthread_create(&ar[1], NULL, (void *)&th2, NULL);
    pthread_create(&ar[2], NULL, (void *)&th3, NULL);

    sleep(1);
    printf("\n %d", p);

    return 0;
}
