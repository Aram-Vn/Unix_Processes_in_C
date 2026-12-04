# Solution: 07 EINTR

## Find it
```
rt_sigaction(SIGALRM, {sa_handler=0x..., sa_mask=[], sa_flags=SA_RESTORER, ...}, NULL, 8) = 0
setitimer(ITIMER_REAL, {it_interval={tv_sec=2, ...}, it_value={tv_sec=2, ...}}, NULL) = 0
read(0, 0x7fff5c35f3a0, 63)             = ? ERESTARTSYS (To be restarted if SA_RESTART is set)
--- SIGALRM {si_signo=SIGALRM, si_code=SI_KERNEL} ---
rt_sigreturn({mask=[]})                 = -1 EINTR (Interrupted system call)
read: Interrupted system call
```
1. `read` blocks waiting for input.
2. At 2 s, `SIGALRM` arrives. The kernel stops `read` (`ERESTARTSYS`) to run the handler.
3. `sa_flags` has **no `SA_RESTART`**, so after the handler the kernel does **not** restart
   `read`; it returns `-1` with `errno = EINTR`.
4. The program treats EINTR as a fatal error.

## Fix A: restart automatically
```c
sa.sa_flags = SA_RESTART;
```

## Fix B: retry (works for every syscall, including ones SA_RESTART doesn't cover, like `poll` or `nanosleep`)
```c
ssize_t n;
do {
    n = read(STDIN_FILENO, name, sizeof(name) - 1);
} while (n == -1 && errno == EINTR);
```
After the fix: `Hello, Aram! (you took 1 ticks)`. The handler still runs; only the read continues.
