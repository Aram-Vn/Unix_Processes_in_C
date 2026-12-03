#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <time.h>
#include <unistd.h>
#include <sys/wait.h>

volatile sig_atomic_t x = 0;

void handle_sigusr1(int sig)
{
    if (x == 0)
    {
        const char msg[] = "\nHINT: it is 5 + 5 + 5\n";
        write(STDOUT_FILENO, msg, sizeof(msg) - 1);
    }

}

int main()
{
    struct sigaction sa = {0};
    sa.sa_flags = SA_RESTART;
    sa.sa_handler = &handle_sigusr1;
    if (sigaction(SIGUSR1, &sa, NULL) == -1)
    {
        perror("sigaction");
        return 1;
    }

    pid_t pid = fork();

    if (pid == -1) return -1;

    if (pid == 0)
    {
        sleep(3);
        kill(getppid(), SIGUSR1);
    }
    else 
    {
        printf("What is 3 * 5: ");
        fflush(stdout);
        scanf("%d", &x);
        if (x == 15)
        {
            printf("yes\n");
        }
        else 
        {
            printf("NO\n");
        }
        wait(NULL);
    }
}
