/*
QUESTION:
Write a System V message-queue sender in C. Create/access a message
queue using a key, accept a message from the user, assign message
type 12, and send the message using msgsnd().
*/
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

struct msgbuf_custom {
    long mtype;
    char text[20];
};

int main(void)
{
    struct msgbuf_custom message;
    key_t key = 1234;
    int queue_id;

    printf("Enter message: ");
    if (scanf("%19s", message.text) != 1)
        return 1;

    message.mtype = 12;
    queue_id = msgget(key, IPC_CREAT | 0666);
    if (queue_id < 0) {
        perror("msgget");
        return 1;
    }

    if (msgsnd(queue_id, &message, strlen(message.text) + 1, 0) == -1) {
        perror("msgsnd");
        return 1;
    }

    printf("Message sent.\n");
    return 0;
}
