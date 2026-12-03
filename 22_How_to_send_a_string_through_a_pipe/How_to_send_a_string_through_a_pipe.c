#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define PIPE_READ  0
#define PIPE_WRITE 1

int main()
{
    int fd[2];
    if (pipe(fd) == -1)
    {
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0)
    {
        return 2;
    }

    if(pid == 0)
    {
        close(PIPE_READ);
        char str[200];

        printf("Input string: ");\
        fflush(stdout);

        if (fgets(str, sizeof(str), stdin) == NULL)
        {
            fprintf(stderr, "Failed to read input\n");
            close(fd[PIPE_WRITE]);
            return 3;
        }

        str[strlen(str) - 1] = '\0';

        int n = strlen(str) + 1;
        if (write(fd[PIPE_WRITE], &n, sizeof(n)) != sizeof(n))
        {
            close(fd[PIPE_WRITE]);
            return 4;
        }
        printf("child sent n %d", n);


        if (write(fd[PIPE_WRITE], str, n) != n)
        {
            close(fd[PIPE_WRITE]);
            return 5;
        }
        printf("child: sent %s", str);

        close(PIPE_WRITE);
    }
    else
    {
        close(PIPE_WRITE);
        char str[200];
        int n = 0;

        if((read(fd[PIPE_READ], &n, sizeof(n))) < 0)
        {
            return 5;
        }

        printf("parent: get n %d", n);


        if((read(fd[PIPE_READ], str, sizeof(char) * n)) < 0)
        {
            return 6;
        }

        printf("parent: get %s", str);
        wait(NULL);
    }
}