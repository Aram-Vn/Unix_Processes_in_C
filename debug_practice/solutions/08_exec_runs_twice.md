# Solution: 08 exec

## Find it
```
[pid 100132] execve("/usr/local/sbin/dat", ["dat"], ...) = -1 ENOENT (No such file or directory)
[pid 100132] execve("/usr/local/bin/dat", ["dat"], ...) = -1 ENOENT
...                                       (every $PATH directory)
[pid 100132] clone(...)                   <- the CHILD forks step 4!
```
The command is `dat` (typo for `date`), so `execvp` fails. `exec` only **doesn't return** when it
succeeds. When it fails, it returns `-1` and the child keeps running the parent's code: the rest of
the `for` loop. So the child also runs step 4 and prints "all finished". The real parent does too,
so you see everything twice.

## Fix
```c
if (pid == 0)
{
    execvp(commands[i][0], commands[i]);
    perror(commands[i][0]);     /* dat: No such file or directory */
    _exit(127);                 /* 127 = "command not found", like the shell */
}
```
- **Always** end the child after `exec`, because `exec` returning means it failed.
- Use `_exit`, not `exit`: `exit` would flush the parent's stdio buffers copied into the child,
  printing buffered output twice. That's a second way to get duplicate output.
- 127 is what shells use for "command not found" (126 is "found but not executable").
