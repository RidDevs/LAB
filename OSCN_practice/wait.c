#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
int main(){

    int p;
    p=fork();
    if(p<0)
        {printf("pipe creation failed");}
    if(p==0)
        {
        printf("\n child process \n");}
    else
        {
        wait(NULL);
        printf("\n parent process \n");}

    return 0;
}
