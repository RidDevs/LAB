/*
QUESTION:
Demonstrate the use of a pthread mutex while two threads
access and modify the shared global variable p.
*/
#include <stdio.h>
#include <pthread.h>
#include <sys/wait.h>
#include <unistd.h>

pthread_mutex_t lock;
int p = 10;

void *th1()
{
    pthread_mutex_lock(&lock);
    printf("\n HELLO T1");
    p = p + 10;
    pthread_mutex_unlock(&lock);
}

void *th2()
{
    pthread_mutex_lock(&lock);
    printf("\n HELLO T2");
    p = p - 1;
    pthread_mutex_unlock(&lock);
}

int main()
{
    pthread_t ar[3];

    pthread_mutex_init(&lock, NULL);

    pthread_create(&ar[1], NULL, (void *)&th1, NULL);
    pthread_create(&ar[2], NULL, (void *)&th2, NULL);

    sleep(1);
    printf("\n %d", p);

    return 0;
}
