#include<stdio.h>
 #include<sys/types.h>
       #include<sys/stat.h>
       #include<fcntl.h>
       #include<unistd.h>
       #include<string.h> 

int main()

{
    char *tmp="/tmp/abc", b[10]={0};

    int p;

    mkfifo(tmp, 0666);
    p=open(tmp, O_RDONLY);
    
    if (p!=-1){
        
    int x=read(p,b,sizeof(b)-1);
        if(x!=-1)
        {
            b[x]='\0';
            printf("%s",b);
            

        }
    }


    return 0;
}