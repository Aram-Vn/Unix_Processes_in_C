# 06 · Zombies: the processes that won't go away

**Skills:** process states, `ps`, `/proc/PID/status`, `wait`, `SIGCHLD`

## Bug report
> "Our `spawner` service starts short jobs. After it runs for a while, `ps` shows lots of
> `<defunct>` processes. Ops says we'll hit the process limit."

## Run it
```bash
cd 06_zombies
./spawner.out &          # runs 60 s in the background
ps -o pid,ppid,stat,cmd --ppid $!
```

## Your task
1. Explain what a `<defunct>` (state `Z`) process is and why these exist.
2. Show it with strace: what syscall is **missing**?
3. Fix it **without** making the service stop to wait for each job.
4. Explain what happens to the zombies when `spawner` itself exits.
