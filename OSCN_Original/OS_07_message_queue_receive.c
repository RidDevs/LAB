/*
QUESTION:
Receive a message of type 12 from a System V message queue
using msgrcv(), display it and remove the queue using msgctl().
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
    struct msgbuf l;
    key_t key = 1234;
    int i, m;

    i = msgget(key, IPC_CREAT | 0666);

    if (i >= 0) {
        m = msgrcv(i, (void *)&l, 20, 12, IPC_NOWAIT);

        if (m > 0)
            printf("\n rcd- %s", l.a);

        msgctl(i, IPC_RMID, 0);
    }

    return 0;
}
