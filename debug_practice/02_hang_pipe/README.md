# 02 · Hang: the pipe that never ends

**Skills:** `strace -f`, `strace -p`, `gdb -p`, `/proc/PID/fd`, pipe EOF rules

## Bug report
> "`counter` sends three messages through a pipe to a child, which counts the bytes.
> It prints `parent: sent everything, waiting for the child` and then hangs forever. No CPU use."

## Run it
```bash
cd 02_hang_pipe
./counter.out            # hangs: press Ctrl+C
```

## Your task
1. Find **which process** is stuck and **in which syscall**.
2. Explain why that syscall never returns.
3. Fix it so both processes finish, and the child prints the byte count.

## Attaching to a running process
Ubuntu only lets you attach to your own child processes (`ptrace_scope=1`). To attach to an
already running program, use `sudo`:
```bash
sudo strace -f -p <PID>
sudo gdb -p <PID>
ls -l /proc/<PID>/fd     # no sudo needed
```
Or start it under the tool from the beginning: `strace -f ./counter.out`.
