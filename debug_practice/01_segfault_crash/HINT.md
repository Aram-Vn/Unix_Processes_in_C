# Hints: 01 segfault

<details><summary>Hint 1: where to start</summary>

Open the core with gdb and type `bt`. Frame `#0` is where the CPU crashed, but that is often
inside libc. Look for the **first frame that is your code**.
</details>

<details><summary>Hint 2: what to look at</summary>

`frame 1` (or `frame 2`) moves into your function. Then `info args` / `print word`.
What is the value of the pointer passed to `strlen`?
</details>

<details><summary>Hint 3: almost the answer</summary>

`word` is `0x0`. Which function returned it, and on which line of `poem.txt` (`print line_no`)?
Look at that line in the file: what is special about it? Read `longest_word()` for that case.
</details>
