# Solution: 02 hang

## Find it
```
$ strace -f -e trace=pipe2,clone,read,write,close,wait4 ./counter.out
[pid 99484] close(4)                    = 0       <- parent closes ITS write end
[pid 99485] <... read resumed>"first messagesecond messagethird"..., 64) = 40
[pid 99485] read(3,  <unfinished ...>             <- child waits for more data forever
[pid 99484] wait4(99485,                          <- parent waits for the child forever
```
The child's open files while it hangs:
```
$ ls -l /proc/<child>/fd
3 -> pipe:[629689]     read end
4 -> pipe:[629689]     write end   <- still open in the child!
```
After `fork()`, the child has its **own copy of both ends**. The parent closed its write end, but
the child never closed its copy. A pipe only reports EOF when *all* write ends are closed, so the
child waits for data from **itself**. It's a deadlock between two processes: the child waits on
`read`, the parent waits on `wait4`.

## Fix
The child must close the end it doesn't use, right after `fork()`:
```c
if (pid == 0)
{
    close(fd[1]);              /* child only reads */
    int rc = run_counter(fd[0]);
    ...
```
Rule: **after fork, each process closes the pipe ends it doesn't use.**
