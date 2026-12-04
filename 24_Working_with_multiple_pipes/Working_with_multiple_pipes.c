#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#include <stdio.h>

#define PIPE_READ  0
#define PIPE_WRITE 1

#define NUM_PIPES 3

static void safe_close(int *fd)
{
    if (*fd >= 0)
    {
        close(*fd);
        *fd = -1;
    }
}

static void close_pipe(int p[2])
{
    safe_close(&p[PIPE_READ]);
    safe_close(&p[PIPE_WRITE]);
}

static void close_all_pipes(int fd[][2], int count)
{
    for (int i = 0; i < count; ++i)
        close_pipe(fd[i]);
}

int main()
{
    int fd[NUM_PIPES][2];

    for (int i = 0; i < NUM_PIPES; ++i)
    {
        if (pipe(fd[i]) == -1)
        {
            perror("pipe");
            return 1;
        }
    }

    pid_t pid_1 = fork();
    if (pid_1 < 0)
    {
        perror("fork");
        close_all_pipes(fd, NUM_PIPES);
        return 2;
    }

    if (pid_1 == 0) // child 0 0 / 1 1
    {
        close(fd[0][PIPE_WRITE]);
        close(fd[1][PIPE_READ]);

        close_pipe(fd[2]);  
        int x = 0;
        if (read(fd[0][PIPE_READ], &x, sizeof(int)) < 0)
        {
            close_all_pipes(fd, NUM_PIPES);
            return 3;
        }
        
        x += 5;
        if (write(fd[1][PIPE_WRITE], &x, sizeof(int)) < 0)
        {
            close_all_pipes(fd, NUM_PIPES);
            return 4;
        }

        close_all_pipes(fd, NUM_PIPES);
        _exit(0);
    }

    pid_t pid_2 = fork();
    if (pid_2 < 0)
    {
        perror("fork");
        close_all_pipes(fd, NUM_PIPES);
        return 5;
    }

    if (pid_2 == 0)
    {

        close_pipe(fd[0]);
        close(fd[1][PIPE_WRITE]);
        close(fd[2][PIPE_READ]);

        int x = 0;
        if (read(fd[1][PIPE_READ], &x, sizeof(x)) < 0)
        {
            close_all_pipes(fd, NUM_PIPES);
            return 6;
        }
        x += 5;

        if (write(fd[2][PIPE_WRITE], &x, sizeof(int)) < 0)
        {
            close_all_pipes(fd, NUM_PIPES);
            return 7;
        }
        close(fd[1][PIPE_READ]);
        close(fd[2][PIPE_WRITE]);
        _exit(0);
    }

    close_pipe(fd[1]);
    close(fd[0][PIPE_READ]);
    close(fd[2][PIPE_WRITE]);

    int x = 0;
    if (write(fd[0][PIPE_WRITE], &x, sizeof(int)) < 0)
    {
        close_all_pipes(fd, NUM_PIPES);
        return 8;
    }

    if (read(fd[2][PIPE_READ], &x, sizeof(int)) < 0)
    {
        close_all_pipes(fd, NUM_PIPES);
        return 9;
    }

    printf("Result: %d", x);

    close(fd[0][PIPE_WRITE]);
    close(fd[2][PIPE_READ]);

    waitpid(pid_1, NULL, 0);
    waitpid(pid_2, NULL, 0);

    return 2;
}