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
        kill(pid, SIGSTOP);

        int t;
        do {
            printf("Time in seconds for execution\n");
            scanf("%d", &t);

            if (t > 0)
            {
                kill(pid, SIGCONT);
                sleep(t);
                kill(pid, SIGSTOP);
            }
        }
        while (t > 0);

        kill(pid, SIGKILL);
        wait(NULL);
    }

}