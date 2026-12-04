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
        perror("pipe");
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0)
    {
        close(fd[PIPE_READ]);
        close(fd[PIPE_WRITE]);
        return 2;
    }

    if(pid == 0)
    {
        close(fd[PIPE_READ]);
        char str[200];

        printf("Input string: ");\
        fflush(stdout);

        if (fgets(str, sizeof(str), stdin) == NULL)
        {
            fprintf(stderr, "Failed to read input\n");
            close(fd[PIPE_WRITE]);
            return 3;
        }

        str[strcspn(str, "\n")] = '\0';

        int n = strlen(str) + 1;
        if (write(fd[PIPE_WRITE], &n, sizeof(n)) != sizeof(n))
        {
            close(fd[PIPE_WRITE]);
            return 4;
        }
        printf("child sent n %d\n", n);


        if (write(fd[PIPE_WRITE], str, n) != n)
        {
            close(fd[PIPE_WRITE]);
            return 5;
        }
        printf("child: sent %s\n", str);

        close(fd[PIPE_WRITE]);
    }
    else
    {
        close(fd[PIPE_WRITE]);
        char str[200];
        int n = 0;

        if (read(fd[PIPE_READ], &n, sizeof(n)) != sizeof(n))
        {
            close(fd[PIPE_READ]);
            waitpid(pid, NULL, 0);
            return 5;
        }

        printf("parent: get n %d\n", n);


        if (read(fd[PIPE_READ], str, n) != n)
        {
            fprintf(stderr, "Failed to receive complete string\n");
            close(fd[PIPE_READ]);
            waitpid(pid, NULL, 0);
            return 6;
        }

        close(fd[PIPE_READ]);
        printf("parent: get %s\n", str);
        wait(NULL);
    }
}