#include<stdio.h>
#include <unistd.h>

void bs(int a[], int len)
{
 
    for(int i=0; i<len-1; i++)
        {for(int j=0; j<len-i-1; j++)
        {if(a[j]<a[j+1])
            {int temp=a[i];
             a[i]=a[j];
            a[j]=temp;}
        }}
        
}




int main()
{   
    int f, p1, p2, fd1[2],fd2[2];

    p1=pipe(fd1);
    p2=pipe(fd2);

    if(p1==0 && p2==0)
    {
        printf("pipes created");
        f=fork();

        if(f==0){
            int a[]={51,42,33,24,15};
            
            write(fd1[1],a,20);
            int max;
            read(fd2[0],&max,4);
            printf("%d",max);
        }

        else
        {int b[5];
         read(fd1[0],b,20);
        bs(b,5);
       
         int m=b[0];
        write(fd2[1],&m, 4);

        }
    }




    return 0;
}