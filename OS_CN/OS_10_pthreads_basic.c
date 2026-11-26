/*
QUESTION:
Write a C program using POSIX threads (pthreads). Create three
threads. Each thread prints its own message and modifies the shared
global integer p. Wait for all threads to finish before printing p.
*/
#include <stdio.h>
#include <pthread.h>

int p = 10;

void *thread1(void *arg)
{
    (void)arg;
    printf("HELLO T1\n");
    p = p + 10;
    return NULL;
}

void *thread2(void *arg)
{
    (void)arg;
    printf("HELLO T2\n");
    p = p - 1;
    return NULL;
}

void *thread3(void *arg)
{
    (void)arg;
    printf("HELLO T3\n");
    p = p * 2;
    return NULL;
}

int main(void)
{
    pthread_t threads[3];

    pthread_create(&threads[0], NULL, thread1, NULL);
    pthread_create(&threads[1], NULL, thread2, NULL);
    pthread_create(&threads[2], NULL, thread3, NULL);

    for (int i = 0; i < 3; i++)
        pthread_join(threads[i], NULL);

    printf("Final value of p = %d\n", p);
    return 0;
}
