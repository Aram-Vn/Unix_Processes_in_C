#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

static char *const commands[][3] = {
    {"echo", "step 1: hello", NULL},
    {"uname", "-s", NULL},
    {"dat", NULL, NULL},
    {"echo", "step 4: goodbye", NULL},
};

int main(void)
{
    int count = sizeof(commands) / sizeof(commands[0]);

    for (int i = 0; i < count; i++)
    {
        pid_t pid = fork();
        if (pid == -1)
        {
            perror("fork");
            return 1;
        }
        if (pid == 0)
        {
            execvp(commands[i][0], commands[i]);
        }

        int status;
        waitpid(pid, &status, 0);
    }

    printf("runner: all %d commands finished\n", count);
    return 0;
}
