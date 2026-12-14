/*
QUESTION:
Create a TCP server using socket(), bind(), listen() and accept().
Send the message "hello jec" to the connected client.
*/
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main()
{
    int x, x1, x3, x4;
    socklen_t x2;
    struct sockaddr_in serv;

    x = socket(AF_INET, SOCK_STREAM, 0);

    if (x == -1) {
        printf("socket error");
        return 0;
    }

    serv.sin_family = AF_INET;
    serv.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv.sin_port = htons(4000);

    x1 = bind(x, (const struct sockaddr *)&serv, sizeof(serv));
    x2 = sizeof(serv);

    x3 = listen(x, 5);
    x4 = accept(x, (struct sockaddr *)&serv, &x2);

    write(x4, "hello jec", 9);
    printf("\n done \n");

    return 0;
}
