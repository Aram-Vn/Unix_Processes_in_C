# 04 · Deadlock: two threads, two locks

**Skills:** threads, `gdb` on a hung process, `info threads`, `thread apply all bt`, mutex owners

## Bug report
> "`bank` moves money between Alice and Bob from two threads. It prints `starting transfers`
> and then hangs forever. 0% CPU."

## Run it
```bash
cd 04_deadlock_threads
./bank.out               # hangs: press Ctrl+C
```

## Your task
1. Show **what each thread is waiting for**, and **who holds** what it waits for.
2. Name the bug and fix it. Make sure both threads still transfer.

## Debugging a hung program with gdb
```bash
gdb ./bank.out
(gdb) run                # wait until it hangs, then press Ctrl+C
(gdb) info threads
(gdb) thread apply all bt
```
Or attach to the running one: `sudo gdb -p $(pgrep bank.out)`.
