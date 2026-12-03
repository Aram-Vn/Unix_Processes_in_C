#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#define PIPE_READ  0
#define PIPE_WRITE 1

int main()
{
    int fd[2];
    if (pipe(fd) == -1)
    {
        perror("pipe");
        return 2;
    }

    pid_t pid = fork();
    if (pid == -1)
    {
        perror("fork");
        return 1;
    }

    if (pid == 0)
    {
        close(fd[PIPE_READ]);
        int n;
        int arr[10];
        srand(time(NULL));
        n = rand() % 10 + 1;
        printf("Child| n:%d\n", n);

        for (int i = 0; i < n; i++)
        {
            arr[i] = rand() % 11;
            printf("Child| arr[%d] :%d\n", i,arr[i] );
        }

        if (write(fd[PIPE_WRITE], &n, sizeof(n)) < 0)
        {
            perror("write");
            return 5;
        }

        if (write(fd[PIPE_WRITE], arr, n * sizeof arr[0]) == -1)
        {
            perror("write array");
            return 5;
        }
        close(fd[PIPE_WRITE]);
    }
    else 
    {
        close(fd[PIPE_WRITE]);
        int n, sum = 0;
        ssize_t bytes_read = read(fd[PIPE_READ], &n, sizeof n);
        if (bytes_read == -1)
        {
            perror("read count");
            return 5;
        }
        if (bytes_read != (ssize_t)sizeof n)
        {
            fprintf(stderr, "Incomplete count\n");
            return 5;
        }

        int arr[10];
        if (n < 1 || n > 10)
        {
            fprintf(stderr, "Invalid array length: %d\n", n);
            return 6;
        }
        printf("Parent| n:%d\n", n);

        size_t expected = n * sizeof arr[0];
        bytes_read = read(fd[PIPE_READ], arr, expected);
        if (bytes_read == -1)
        {
            perror("read array");
            return 6;
        }
        if (bytes_read != (ssize_t)expected)
        {
            fprintf(stderr, "Incomplete array\n");
            return 6;
        }

        for (int i = 0; i < n; ++i)
        {
            printf("parent arr[%d]: %d\n", i, arr[i]);
            sum += arr[i];
        }
        printf("parent| sum: %d\n", sum);

        close(fd[PIPE_READ]);
        wait(NULL);
    }

    return 0;
}
