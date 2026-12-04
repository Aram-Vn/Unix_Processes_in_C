# Solution: 09 corruption

## Find it
```
(gdb) watch current.is_admin
(gdb) continue
Hardware watchpoint 2: current.is_admin
Old value = 0
New value = 120
__strcpy_avx2 () at ../sysdeps/x86_64/multiarch/strcpy-avx2.S:148
(gdb) bt
#1  start_session (user="visitor_x") at login.c:17      <- strcpy(current.user, user)
```
- `user` is `char[8]`, and `is_admin` comes right after it in memory.
- `"visitor_x"` is 9 characters + `\0` = **10 bytes**, so `strcpy` writes 2 bytes past the end of `user`.
- Byte 9 is `'x'` = 120, and it lands in the first byte of `is_admin`. Non-zero means admin.

The `is_admin` check runs **before** the copy, so the overflow overwrites the correct value.

## Fix
Never copy without a size limit:
```c
snprintf(current.user, sizeof(current.user), "%s", user);   /* truncates to "visitor" */
```
Better: reject names that are too long, or make the buffer big enough and check the length.

## Why it's a security bug
The user controls the input (a command-line argument here, a network packet in a server), and
it overwrites **privilege data**. That's a classic buffer overflow. Tools that find these:
`-fsanitize=address` (ASan), `-D_FORTIFY_SOURCE=2` with `-O2`, `valgrind`.
