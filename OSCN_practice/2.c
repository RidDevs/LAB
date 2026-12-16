#include <stdio.h>
     #include <sys/msg.h>
#include<string.h>
struct msgbuff{
    long x;
    char ar[10];
};
int main()
{
    int p= msgget(1234,IPC_CREAT | 0666);
    char a[6]={0};
    if (p!=-1){
           struct msgbuff l;
        l.x=12;
        
        int y=msgrcv(p,(void *)&l,sizeof(a),l.x,IPC_NOWAIT);
        strcpy(a,l.ar);
        printf("%s",a);

    }
   

    return 0;}