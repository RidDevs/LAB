#include<stdio.h>
 #include <sys/types.h>
       #include <sys/stat.h>
       #include <fcntl.h>
       #include <unistd.h>

int main(){


    char *tmp= "/tmp/abc";
    char b[5];

    mkfifo(tmp, 0666);

    int p= open(tmp, O_RDONLY);

   
    if (p!=-1){

         int n= read(p,b,5);
         if (n!=-1){
            b[n]='\0';
            
            printf("%s",b);
             }    }




    return 0;
}