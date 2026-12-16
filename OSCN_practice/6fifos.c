#include<stdio.h>
 #include <sys/types.h>
       #include <sys/stat.h>
       #include <fcntl.h>
       #include <unistd.h>
int main(){


    char *tmp= "/tmp/aba";
    char a[5]="hello";

    mkfifo(tmp, 0666);

    int p= open(tmp, O_WRONLY);

   
    if (p!=-1){

         write(p,a,5);
    }


    return 0;
}