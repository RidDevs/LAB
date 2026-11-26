/*
QUESTION:
Write a System V message-queue receiver in C. Access the message queue,
receive a message of type 12 using msgrcv(), display it, and remove
the message queue using msgctl().
*/
#include <stdio.h>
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

    queue_id = msgget(key, IPC_CREAT | 0666);
    if (queue_id < 0) {
        perror("msgget");
        return 1;
    }

    if (msgrcv(queue_id, &message, sizeof(message.text), 12, 0) < 0) {
        perror("msgrcv");
        return 1;
    }

    printf("Received: %s\n", message.text);

    if (msgctl(queue_id, IPC_RMID, NULL) == -1)
        perror("msgctl");

    return 0;
}
