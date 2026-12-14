#include<stdio.h>
#include<unistd.h>
#include<sys/wait.h>
int main()
{
 int p;

 p=fork();

 if(p==0)
 {printf("fork success child1");
 sleep(10);
 printf("fork success child2");
}
 
 else
    {
    wait(NULL);
    printf("parent");}
 return 0;

}
