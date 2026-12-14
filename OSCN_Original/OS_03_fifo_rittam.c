/*
QUESTION:
Create a named pipe /tmp/rittam and write a string into it.
*/
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>

int main()
{
    char *tmp = "/tmp/rittam", a[10];
    int p, i;

    mkfifo(tmp, 0666);
    printf("\n enter the string \n");
    scanf("%9s", a);

    p = open(tmp, O_WRONLY);

    if (p >= 0) {
        write(p, a, strlen(a));
        printf("%s", a);
    } else {
        printf("error");
    }

    return 0;
}
