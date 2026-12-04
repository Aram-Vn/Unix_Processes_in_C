# Solution: 03 config

## Find it
```
$ strace -e trace=%file ./greeter.out
openat(AT_FDCWD, "config/greeter.conf", O_RDONLY) = -1 ENOENT (No such file or directory)
greeter: failed to initialize
+++ exited with 2 +++
```
The program looks for `config/greeter.conf`, but the file is `conf/greeter.conf`.
`AT_FDCWD` means the path is **relative to the current directory**, so it would also fail if run
from another folder, even with the right name.

## Fix
```c
#define CONFIG_PATH "conf/greeter.conf"
...
if (f == NULL)
{
    perror(CONFIG_PATH);       /* prints: conf/greeter.conf: No such file or directory */
    return -1;
}
```
Better still: don't depend on the current directory. Accept the path as an argument or an
environment variable, or look in a fixed system path like `/etc/greeter.conf`.

## What to say
"The message hid the cause, so I traced only file syscalls. The failing `openat` showed the exact
path and errno. I fixed the path and made the error message include the path and `strerror(errno)`."
