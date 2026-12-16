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
    char a[6]="hello";
    if (p!=-1){
        struct msgbuff l;
        l.x=12;
        strcpy(l.ar,a);
        int y=msgsnd(p,(const void *)&l,sizeof(a),IPC_NOWAIT);


    }
   

    return 0;}