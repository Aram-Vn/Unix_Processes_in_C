# Hints: 02 hang

<details><summary>Hint 1: where to start</summary>

`strace -f ./counter.out`. Look at the **last line of each PID**: which syscalls never finished?
</details>

<details><summary>Hint 2: what to look at</summary>

The child is blocked in `read(3, ...)` and the parent in `wait4(...)`. The parent waits for the
child, so the real question is: **why does the child's `read` never return 0 (EOF)?**

`read` on a pipe returns 0 only when **every** write end of the pipe is closed, in **all processes**.
</details>

<details><summary>Hint 3: almost the answer</summary>

While it hangs, run `ls -l /proc/<child PID>/fd` (find the PID with `pgrep -P <parent PID>`).
Which pipe ends does the **child** still have open? Who is going to close them?
</details>
