#include <stdlib.h>
#include <stdio.h>
#include <signal.h>

void handle_sigtstp(int sig)
{
    printf("Stop NOT allowed\n");
}


void handle_sigcont(int sig)
{
    printf("Input num: \n");
    fflush(stdout);
}


int main()
{
    struct sigaction sa;
    sa.sa_handler = &handle_sigcont;
    sa.sa_flags = SA_RESTART;
    sigaction(SIGCONT, &sa, NULL);

    // signal(SIGTSTP, &handle_sigcont); 
  
    int x;
    printf("Input num: \n");
    scanf("%d", &x);
    printf("Result of %d * 5 = %d\n", x, x * 5);
    return 0;
}