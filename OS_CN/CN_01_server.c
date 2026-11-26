/*
QUESTION:
Write a TCP socket server program in C. Create an IPv4 stream socket,
bind it to 127.0.0.1 on port 4000, listen for a client, accept one
connection, and send the message "hello jec" to the client.
*/
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(void)
{
    int server_fd, client_fd;
    struct sockaddr_in server;
    socklen_t addr_len = sizeof(server);
    const char message[] = "hello jec";

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        return 1;
    }

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    server.sin_port = htons(4000);

    if (bind(server_fd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind");
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, 5) < 0) {
        perror("listen");
        close(server_fd);
        return 1;
    }

    printf("Server waiting for a client...\n");
    client_fd = accept(server_fd, (struct sockaddr *)&server, &addr_len);
    if (client_fd < 0) {
        perror("accept");
        close(server_fd);
        return 1;
    }

    write(client_fd, message, strlen(message));
    printf("Message sent to client.\n");

    close(client_fd);
    close(server_fd);
    return 0;
}
