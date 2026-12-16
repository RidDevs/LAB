#include<stdio.h>
#include <sys/msg.h>
#include <string.h>

struct msgbuff{

    long x;
    char a[10];
}
;

int main()

{
char ar[20]; 
struct msgbuff l;


int i=msgget(1234,IPC_CREAT | 0666);

if (i!=-1){
    l.x=12;
    
    int m=msgrcv(i, (void *)&l, 20, 12, IPC_NOWAIT);
    if (m!=-1){
        strcpy(ar, l.a);
        printf("%s",ar);
    }


}

    return 0;
}