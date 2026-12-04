#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

static const char *messages[] = {
    "first message",
    "second message",
    "third message",
};

/* Child: count bytes until the parent is done writing. */
static int run_counter(int read_fd)
{
    char buf[64];
    long total = 0;
    ssize_t n;

    while ((n = read(read_fd, buf, sizeof(buf))) > 0)
        total += n;

    if (n < 0)
    {
        perror("child: read");
        return 1;
    }
    printf("child: received %ld bytes\n", total);
    return 0;
}

int main(void)
{
    int fd[2];
    if (pipe(fd) == -1)
    {
        perror("pipe");
        return 1;
    }

    pid_t pid = fork();
    if (pid == -1)
    {
        perror("fork");
        return 2;
    }

    if (pid == 0)
    {
        int rc = run_counter(fd[0]);
        close(fd[0]);
        exit(rc);
    }

    close(fd[0]);
    for (size_t i = 0; i < sizeof(messages) / sizeof(messages[0]); i++)
    {
        if (write(fd[1], messages[i], strlen(messages[i])) == -1)
        {
            perror("parent: write");
            return 3;
        }
    }
    close(fd[1]);
    printf("parent: sent everything, waiting for the child\n");

    int status;
    waitpid(pid, &status, 0);
    printf("parent: child exited with %d\n", WEXITSTATUS(status));
    return 0;
}
