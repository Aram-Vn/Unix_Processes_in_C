#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <time.h>
#include <sys/wait.h>

int main()
{
    pid_t pid = fork();

    if (pid == -1) return 1;

    if (pid == 0) // child
    {
        int err = execlp("ping", "ping", "-c", "3", "google.com", NULL);
        if (err == -1)
        {
            printf("Could not find the program to execute");
            return EXIT_FAILURE;
        }
    }
    else // parent
    {
        int wait_status;
        wait(&wait_status);

        if (WIFEXITED(wait_status))
        {

        }

        printf("Parent: some post processing");
    }

    return 0;
}