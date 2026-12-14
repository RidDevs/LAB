#include<stdio.h>
#include<string.h>
#include<unistd.h>
int main()
{   int p, fd[2];

    p=pipe(fd);

    if (p==0){
                int f=fork();

                if (f==0)
                    {printf("child process\n");
                     char a[]="hello";
                     write(fd[1],a,5);
                     
                    }
                
                if (f>0)
                {printf("parent process\n");
                char b[5];
                read(fd[0],b,5);
                
                printf("%s",b);
                

            }
    }
    else{//pipe fail
    }



    return 0;
}