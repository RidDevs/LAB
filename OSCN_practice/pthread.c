#include<stdio.h>
#include<pthread.h>
#include<unistd.h>

int p=10;
pthread_mutex_t lock;

void *th1(void *arg)
{   (void)arg;
    pthread_mutex_lock(&lock);
    printf("thread1");
    p=p*9;
     pthread_mutex_unlock(&lock);
}

void *th2(void *arg)
   {   (void)arg;
     pthread_mutex_lock(&lock);
    printf("thread2");
    p=p+19;
        pthread_mutex_unlock(&lock);
}

void *th3(void *arg)
 {   (void)arg;
     pthread_mutex_lock(&lock);
    printf("thread3");
    p=p-1;
        pthread_mutex_unlock(&lock);
}

int main()
{ 
    pthread_t ar[3];
    pthread_mutex_init(&lock, NULL);

    pthread_create(&ar[0],NULL,th1, NULL);
    pthread_create(&ar[1],NULL,th2, NULL);
    pthread_create(&ar[2],NULL,th3, NULL);
  
    for(int i=0;i<3; i++ )
   { pthread_join(ar[i],NULL);}


    printf("%d", p);
    return 0;
}