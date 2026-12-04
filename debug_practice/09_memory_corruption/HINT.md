# Hints: 09 corruption

<details><summary>Hint 1: the tool</summary>

A **watchpoint** stops the program whenever a variable changes, wherever that happens:
```
(gdb) break start_session
(gdb) run visitor_x
(gdb) watch current.is_admin
(gdb) continue
```
</details>

<details><summary>Hint 2: what to look at</summary>

The watchpoint stops in a libc function (that's the code writing the memory). `bt` shows which of
**your** lines called it. Note the new value: print it as a character with `p/c 120`.
</details>

<details><summary>Hint 3: almost the answer</summary>

`ptype current` and `p sizeof(current.user)`. How long is `"visitor_x"`, counting its `\0`?
Where do the extra bytes go? `p &current.user` and `p &current.is_admin` show the addresses.
</details>
