#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>
#include <sys/wait.h>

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

    pid_t pid_1 = fork();
    if (pid_1 < 0)
    {
        close(fd[PIPE_READ]);
        close(fd[PIPE_WRITE]);
        return 2;
    }

    if (pid_1 == 0)
    {
        dup2(fd[PIPE_WRITE], STDOUT_FILENO);
        close(fd[PIPE_READ]);
        close(fd[PIPE_WRITE]);

        execlp("ping", 
                "ping", "-c", "3", "google.com", NULL);
    }

    pid_t pid_2 = fork();
    if (pid_2 < 0)
    {
        close(fd[PIPE_READ]);
        close(fd[PIPE_WRITE]);
        return 3;
    }
    
    if (pid_2 == 0)
    {
        dup2(fd[PIPE_READ], STDIN_FILENO);
        close(fd[PIPE_READ]);
        close(fd[PIPE_WRITE]);

        execlp("grep", 
                "grep", "rtt", NULL);
    }

    close(fd[PIPE_READ]);
    close(fd[PIPE_WRITE]);
    
    waitpid(pid_1, NULL, 0);
    waitpid(pid_2, NULL, 0);

    return 0;
}