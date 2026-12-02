#include <stdio.h>
#include <unistd.h>
#include <stdio.h>
#include <time.h>
#include <sys/wait.h>
#include <signal.h>

int main()
{
    pid_t pid = fork();

    if (pid == -1)
    {
        perror("fork");
        return 1;
    }

    if (pid == 0)
    {
        while (1)
        {
            printf("child: \n");
            usleep(90000);
        }
    }
    else 
    {
        sleep(1);
        kill(pid, SIGKILL);
        wait(NULL);
    }

}