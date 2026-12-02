#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <time.h>
#include <sys/wait.h>
#include <fcntl.h>

int main()
{
    pid_t pid = fork();

    if (pid == -1) 
    {
        perror("fork");
        return EXIT_FAILURE;
    }   

    if (pid == 0) // child
    {
        int file = open("ping_results.txt", O_WRONLY | O_CREAT, 0777);

        if (file == -1)
        {
            printf("cant open file");
            perror("open");
            return -1;
        }

        if (dup2(file, STDOUT_FILENO) == -1) 
        {
            perror("dup2");
            close(file);
            return EXIT_FAILURE;
        }
        close(file);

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
        waitpid(pid, &wait_status, 0);

        if (WIFEXITED(wait_status))
        {
            int status_code = WEXITSTATUS(wait_status);
            if (status_code == 0)
                printf("SUCCESS\n");
            else 
                printf("FAILURE with status code: %d\n", status_code);
        }
        else if (WIFSIGNALED(wait_status))  
        {
            printf("CHILD terminated ny signal: %d\n",
                    WTERMSIG(wait_status));
        }
        printf("Parent: some post processing\n");
    }

    return 0;
}