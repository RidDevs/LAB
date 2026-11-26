/*
QUESTION:
Write a System V shared-memory reader. Access the shared-memory
segment using the same key as the writer, attach it with shmat(),
and display the string stored in shared memory.
*/
#include <stdio.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>

int main(void)
{
    int shmid;
    char *shared_memory;

    shmid = shmget((key_t)1234, 20, IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("shmget");
        return 1;
    }

    shared_memory = (char *)shmat(shmid, NULL, 0);
    if (shared_memory == (char *)-1) {
        perror("shmat");
        return 1;
    }

    printf("Shared memory contains: %s\n", shared_memory);

    shmdt(shared_memory);
    return 0;
}
