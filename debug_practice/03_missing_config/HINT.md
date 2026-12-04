# Hints: 03 config

<details><summary>Hint 1: where to start</summary>

`strace ./greeter.out` and look at the lines just before the error message is written.
</details>

<details><summary>Hint 2: less noise</summary>

`strace -e trace=%file ./greeter.out` shows only syscalls that take a file name.
`strace -Z ./greeter.out` shows only **failed** syscalls.
</details>

<details><summary>Hint 3: almost the answer</summary>

Look for `= -1 ENOENT`. Compare the path in that line with the files in the folder.
</details>
