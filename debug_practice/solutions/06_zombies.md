# Solution: 06 zombies

## Find it
```
$ ps -o pid,ppid,stat,cmd --ppid <spawner PID>
  99177   99175 Z    [spawner.out] <defunct>
  ...(10 of them)
```
strace shows `clone` (fork) 10 times and each child's `exit_group(0)`, but **no `wait4`** in the parent.

A child that exits stays a **zombie** until its parent collects its exit status with
`wait`/`waitpid`. The memory is freed, but the PID and process-table entry stay. Too many and
`fork()` fails with `EAGAIN`.

## Fix
Reap children asynchronously when they exit:
```c
static void reap_children(int sig)
{
    (void)sig;
    int saved = errno;                  /* waitpid may change errno */
    while (waitpid(-1, NULL, WNOHANG) > 0)
        ;                               /* one SIGCHLD can stand for several children */
    errno = saved;
}
...
struct sigaction sa = {0};
sa.sa_handler = reap_children;
sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;
sigemptyset(&sa.sa_mask);
sigaction(SIGCHLD, &sa, NULL);
```
Result: `zombies: 0`. Simplest alternative if you don't need exit codes: `signal(SIGCHLD, SIG_IGN);`
(the kernel then reaps children automatically).

**When the parent exits:** its zombies are re-parented to `init` (PID 1, or a "subreaper"),
which reaps them, so they disappear. That's why the problem only matters for **long-running** parents.
