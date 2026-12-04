#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define JOBS 10

static void do_job(int id)
{
    usleep(200 * 1000);
    printf("  job %d done (pid %d)\n", id, getpid());
    exit(0);
}

int main(void)
{
    printf("spawner pid %d: starting %d jobs, then serving for 60 s\n", getpid(), JOBS);
    fflush(stdout);

    for (int i = 1; i <= JOBS; i++)
    {
        pid_t pid = fork();
        if (pid == -1)
        {
            perror("fork");
            return 1;
        }
        if (pid == 0)
            do_job(i);
        usleep(100 * 1000);
    }

    /* the "server" keeps running and doing other work */
    for (int s = 0; s < 60; s++)
        sleep(1);
    return 0;
}
