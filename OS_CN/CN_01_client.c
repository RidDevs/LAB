/*
QUESTION:
Write a TCP socket client program in C. Connect to the server at
127.0.0.1 on port 4000, receive the message sent by the server,
and display it.
*/
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(void)
{
    int sock_fd;
    char buffer[40] = {0};
    struct sockaddr_in server;

    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        perror("socket");
        return 1;
    }

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    server.sin_port = htons(4000);

    if (connect(sock_fd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect");
        close(sock_fd);
        return 1;
    }

    ssize_t n = read(sock_fd, buffer, sizeof(buffer) - 1);
    if (n < 0) {
        perror("read");
    } else {
        buffer[n] = '\0';
        printf("Received: %s\n", buffer);
    }

    close(sock_fd);
    return 0;
}
