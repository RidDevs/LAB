/*
QUESTION:
Using two unnamed pipes and fork(), demonstrate communication between
a child and parent process. The child sends an integer array to the
parent. The parent sorts the array using bubble sort, finds the
maximum element, and sends the maximum back to the child.
*/
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

void bubble_sort(int arr[], int len)
{
    for (int i = 0; i < len - 1; i++) {
        for (int j = 0; j < len - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main(void)
{
    int child_to_parent[2], parent_to_child[2];
    int values[6] = {11, 14, 16, 9, 4, 1};
    pid_t pid;

    if (pipe(child_to_parent) == -1 || pipe(parent_to_child) == -1) {
        perror("pipe");
        return 1;
    }

    pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        int maximum;
        close(child_to_parent[0]);
        close(parent_to_child[1]);

        printf("Child: writing array to pipe\n");
        write(child_to_parent[1], values, sizeof(values));
        close(child_to_parent[1]);

        read(parent_to_child[0], &maximum, sizeof(maximum));
        close(parent_to_child[0]);
        printf("Child: maximum value = %d\n", maximum);
    } else {
        int received[6], maximum;
        close(child_to_parent[1]);
        close(parent_to_child[0]);

        read(child_to_parent[0], received, sizeof(received));
        close(child_to_parent[0]);

        printf("Parent: received array = ");
        for (int i = 0; i < 6; i++)
            printf("%d ", received[i]);
        printf("\n");

        bubble_sort(received, 6);
        maximum = received[5];
        printf("Parent: maximum element = %d\n", maximum);

        write(parent_to_child[1], &maximum, sizeof(maximum));
        close(parent_to_child[1]);
        wait(NULL);
    }

    return 0;
}
