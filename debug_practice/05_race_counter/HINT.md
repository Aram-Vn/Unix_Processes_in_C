# Hints: 05 race

<details><summary>Hint 1: the tool</summary>

ThreadSanitizer finds data races:
```bash
gcc -g -fsanitize=thread hits.c -o tsan.out
setarch -R ./tsan.out     # setarch -R is needed on this kernel, or TSan fails with "unexpected memory mapping"
```
</details>

<details><summary>Hint 2: what does ++ do?</summary>

In gdb: `disassemble record_hits`. How many CPU instructions is `total_hits++`?
What happens if two threads run them at the same time?
</details>

<details><summary>Hint 3: almost the answer</summary>

`total_hits++` is **load, add, store**. Two threads can load the same old value, both add 1, and
both store, so one increment is lost. Protect it with a mutex, or use an atomic operation.
</details>
