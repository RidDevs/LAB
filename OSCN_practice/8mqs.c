#include<stdio.h>
 #include <sys/msg.h>
#include <string.h>

struct msgbuff{

    long x;
    char a[10];
};


int main()

{ 

char ar[20]="hello world"; 
struct msgbuff l;

int i=msgget(1234,IPC_CREAT | 0666);

if (i!=-1){
    l.x=12;
    strcpy(l.a, ar);
    int m=msgsnd(i, (void *)&l,strlen(ar), IPC_NOWAIT);

}



    return 0;
}