/*
QUESTION:
Write a message to a System V message queue using msgget()
and msgsnd(). The message type is 12.
*/
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

struct msgbuf {
    long x;
    char a[20];
};

int main()
{
    char as[20];
    struct msgbuf l;
    key_t key = 1234;
    int i, m;

    printf("\n enter msge");
    scanf("%19s", as);

    i = msgget(key, IPC_CREAT | 0666);

    if (i >= 0) {
        l.x = 12;
        strcpy(l.a, as);
        m = msgsnd(i, (void *)&l, strlen(as), IPC_NOWAIT);

        if (m == 0)
            printf("\n sent");
    }

    return 0;
}
