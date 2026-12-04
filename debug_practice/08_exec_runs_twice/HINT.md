# Hints: 08 exec

<details><summary>Hint 1: where to start</summary>

`strace -f -e trace=execve,clone,exit_group ./runner.out`. Follow the PID of the third child.
</details>

<details><summary>Hint 2: what to look at</summary>

The third child's `execve` fails for every directory in `$PATH`. `execvp` **returns** when it
fails. What code does the child run next?
</details>

<details><summary>Hint 3: almost the answer</summary>

After a failed `execvp`, the child falls out of the `if` and continues the **parent's loop**. It
forks step 4 itself and prints "all finished". Add `perror` + `_exit(127)` after `execvp`.
Why `_exit` and not `exit`?
</details>
