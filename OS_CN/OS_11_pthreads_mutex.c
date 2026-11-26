/*
QUESTION:
Write a C program demonstrating mutual exclusion using a POSIX
pthread mutex. Create two threads that access and modify the shared
global variable p. Protect the critical section with mutex lock and
unlock operations.
*/
#include <stdio.h>
#include <pthread.h>

int p = 10;
pthread_mutex_t lock;

void *thread1(void *arg)
{
    (void)arg;
    pthread_mutex_lock(&lock);
    printf("HELLO T1\n");
    p = p + 10;
    pthread_mutex_unlock(&lock);
    return NULL;
}

void *thread2(void *arg)
{
    (void)arg;
    pthread_mutex_lock(&lock);
    printf("HELLO T2\n");
    p = p - 1;
    pthread_mutex_unlock(&lock);
    return NULL;
}

int main(void)
{
    pthread_t threads[2];

    pthread_mutex_init(&lock, NULL);

    pthread_create(&threads[0], NULL, thread1, NULL);
    pthread_create(&threads[1], NULL, thread2, NULL);

    pthread_join(threads[0], NULL);
    pthread_join(threads[1], NULL);

    printf("Final value of p = %d\n", p);
    pthread_mutex_destroy(&lock);
    return 0;
}
