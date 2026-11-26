/*
QUESTION:
Write a System V shared-memory program that creates/gets a shared
memory segment, attaches it with shmat(), reads a string from the
user, and copies the string into shared memory.
*/
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <unistd.h>

int main(void)
{
    int shmid;
    char *shared_memory;
    char input[20];

    printf("Enter data: ");
    if (scanf("%19s", input) != 1)
        return 1;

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

    strcpy(shared_memory, input);
    printf("Data written to shared memory.\n");

    shmdt(shared_memory);
    return 0;
}
