# 07 · "Interrupted system call"

**Skills:** signals, `sigaction`, `SA_RESTART`, `EINTR` / `ERESTARTSYS` in strace

## Bug report
> "`ticker` asks for your name. If you answer quickly, it works. If you take more than
> 2 seconds, it fails with `read: Interrupted system call`."

## Run it
```bash
cd 07_interrupted_read
./ticker.out             # wait 3 seconds before typing
(sleep 3; echo Aram) | ./ticker.out     # same thing, automatic
```

## Your task
1. Use strace to show the exact sequence: syscall, signal, result.
2. Explain why `read` fails even though nothing is wrong with stdin.
3. Fix it two different ways.
