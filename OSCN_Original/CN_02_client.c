/*
QUESTION:
Create a TCP client using socket() and connect() to connect
to 127.0.0.1, receive the server message and display it.
*/
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main()
{
    int x, x1;
    char buff[40] = {0};
    struct sockaddr_in serv;

    x = socket(AF_INET, SOCK_STREAM, 0);

    if (x == -1) {
        printf("socket error");
        return 0;
    }

    serv.sin_family = AF_INET;
    serv.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv.sin_port = htons(4000);

    x1 = connect(x, (struct sockaddr *)&serv, sizeof(serv));
    read(x, buff, 40);

    printf("%s \n", buff);
    printf("\n done \n");

    return 0;
}
