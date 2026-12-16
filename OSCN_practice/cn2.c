#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
int main()

{   int x, x1;

    struct sockaddr_in serv;
    char a[40]={0};


    x=socket(AF_INET,SOCK_STREAM,0);

    if (x==-1){printf("socket error");}

    serv.sin_family=AF_INET;
    serv.sin_addr.s_addr=inet_addr("127.0.0.1");
    serv.sin_port=htons(4000);



    x1=connect(x,(const struct sockaddr *)&serv,sizeof(serv));

    read(x,a,40);
    printf("%s",a);


    return 0;
}