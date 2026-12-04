# Hints: 04 deadlock

<details><summary>Hint 1: where to start</summary>

0% CPU + no output means everyone is **waiting**. In gdb: `thread apply all bt`.
Ignore the libc frames (`futex_wait`, `__lll_lock_wait`) and find the frame in `bank.c` for each thread.
</details>

<details><summary>Hint 2: what to look at</summary>

Both worker threads are in `pthread_mutex_lock` on line 26. Look at the `mutex=` argument:
which account's lock is each thread waiting for? Look at `from=` and `to=`.
</details>

<details><summary>Hint 3: almost the answer</summary>

`print alice.lock.__data.__owner` and `print bob.lock.__data.__owner` give the **thread ID (LWP)**
holding each lock. Compare them with `info threads`. Draw who holds what and who waits for what.
</details>
