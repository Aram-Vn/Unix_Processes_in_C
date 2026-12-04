# Hints: 07 EINTR

<details><summary>Hint 1: where to start</summary>

`(sleep 3; echo Aram) | strace ./ticker.out`. Look at the last ~6 lines.
You've seen `ERESTARTSYS` before (in lesson 22's trace).
</details>

<details><summary>Hint 2: what changed</summary>

What signal arrives at 2 seconds? Look at how its handler was installed: the `rt_sigaction` line
near the top. What is in `sa_flags`?
</details>

<details><summary>Hint 3: almost the answer</summary>

Without `SA_RESTART`, a syscall interrupted by a signal **with a handler** returns `-1 EINTR`
instead of continuing. Either add the flag, or retry `read` when `errno == EINTR`.
</details>
