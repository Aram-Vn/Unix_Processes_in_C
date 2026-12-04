# Hints: 06 zombies

<details><summary>Hint 1: what is a zombie?</summary>

`cat /proc/<zombie PID>/status`: look at `State:`. A zombie has exited but still has an entry in
the process table that holds its exit code. Who is supposed to collect that exit code?
</details>

<details><summary>Hint 2: strace</summary>

`strace -f -e trace=clone,wait4,exit_group ./spawner.out`. You see children created and
exiting. Which syscall that collects a child's status never appears?
</details>

<details><summary>Hint 3: almost the answer</summary>

The parent never calls `wait()`/`waitpid()`. It can't block in `wait` because it has other work,
so it needs to reap children **when they exit**: the `SIGCHLD` signal plus `waitpid(-1, ..., WNOHANG)`
in a loop.
</details>
