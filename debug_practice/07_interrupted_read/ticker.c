#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <sys/time.h>

static volatile sig_atomic_t ticks = 0;

static void on_tick(int sig)
{
    (void)sig;
    ticks++;
}

int main(void)
{
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = on_tick;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGALRM, &sa, NULL);

    /* tick every 2 seconds while we wait for the user */
    struct itimerval timer = {{2, 0}, {2, 0}};
    setitimer(ITIMER_REAL, &timer, NULL);

    printf("Type your name and press Enter: ");
    fflush(stdout);

    char name[64];
    ssize_t n = read(STDIN_FILENO, name, sizeof(name) - 1);
    if (n < 0)
    {
        perror("read");
        return 1;
    }
    name[n] = '\0';
    name[strcspn(name, "\n")] = '\0';

    printf("Hello, %s! (you took %d ticks)\n", name, (int)ticks);
    return 0;
}
