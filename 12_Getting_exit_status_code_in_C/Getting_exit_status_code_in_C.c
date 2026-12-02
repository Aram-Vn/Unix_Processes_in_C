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
            printf("Could not find the program to execute\n");
            perror("execlp");
            return EXIT_FAILURE;
        }
    }
    else // parent
    {
        int wait_status;
        wait(&wait_status);

        if (WIFEXITED(wait_status))
        {
            int status_code = WEXITSTATUS(wait_status);
            if (status_code == 0)
            {
                printf("SUCCESS\n");
            }
            else 
            {
                printf("FAILURE with status code: %d\n", status_code);
            }

        }

        printf("Parent: some post processing\n");
    }

    return 0;
}