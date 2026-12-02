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
        execlp("ping", "ping", "-c", "3", "google.com", NULL);
        perror("execlp");
        return EXIT_FAILURE;    
    }
    else // parent
    {
        wait(NULL);
        printf("Parent: some post processing");
    }

    return 0;
}

