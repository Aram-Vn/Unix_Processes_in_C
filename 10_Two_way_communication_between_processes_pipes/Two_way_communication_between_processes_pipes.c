#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
    int p1_ch_to_par[2];
    int p2_par_to_ch[2];

    if (pipe(p1_ch_to_par) == -1) return 1;
    if (pipe(p2_par_to_ch) == -1) return 1;

    pid_t pid = fork();
    if (pid == -1) return 2;

    if (pid == 0) // child
    {
        close(p1_ch_to_par[STDIN_FILENO]);
        close(p2_par_to_ch[STDOUT_FILENO]);
        int x;
        if (read(p2_par_to_ch[STDIN_FILENO], &x, sizeof(x)) == -1) return 3;
        printf("Child Received %d\n", x);
        
        x *= 4;
        if (write(p1_ch_to_par[STDOUT_FILENO], &x, sizeof(x)) == -1) return 3;
        printf("Child Wrote x:%d\n", x);

        close(p1_ch_to_par[STDOUT_FILENO]);
        close(p2_par_to_ch[STDIN_FILENO]);
    }
    else // Parent 
    {;
        close(p1_ch_to_par[STDOUT_FILENO]);
        close(p2_par_to_ch[STDIN_FILENO]);

        srand(time(NULL));
        int y = rand() % 10;
        
        if (write(p2_par_to_ch[STDOUT_FILENO], &y, sizeof(y)) == -1) return 3;
        printf("Parent Wrote y:%d\n", y);
        
        if (read(p1_ch_to_par[STDIN_FILENO], &y, sizeof(y)) == -1) return 3;
        printf("Parent Received y:%d\n", y);

        close(p1_ch_to_par[STDIN_FILENO]);
        close(p2_par_to_ch[STDOUT_FILENO]);
        wait(NULL);
    }

    return 0;
}