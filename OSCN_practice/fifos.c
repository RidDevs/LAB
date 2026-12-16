#include<stdio.h>
 #include<sys/types.h>
       #include<sys/stat.h>
       #include<fcntl.h>
       #include<unistd.h>
       #include<string.h> 

int main()

{
    char *tmp="/tmp/abc", a[10];

    int p;
    printf("input- \n");
    scanf("%9s",a );

    mkfifo(tmp, 0666);
    p=open(tmp, O_WRONLY);
    
    if (p!=-1){
        
        write(p,a,strlen(a));

    }


    return 0;
}