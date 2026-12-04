# Debugging practice: strace and gdb

Nine small programs, each with **one real bug**: a crash, a hang, a wrong result, or a security hole.
Find each bug **with tools** (strace, gdb, `/proc`, sanitizers), not just by reading the code,
then fix it.

Each folder has:
- `README.md`: the bug report, how to run it and your task (no spoilers)
- `HINT.md`: three hints, from gentle to almost the answer; open them one at a time
- the program source, e.g. `counter.c` (keep it unchanged, to compare with)
- `solution_<name>.c`: a copy of the source; **write your fix here**. Git ignores these files.

`make` builds both: `counter.out` (the bug) and `solution_counter.out` (your fix).
In VS Code, `Ctrl+Shift+B` and `Ctrl+Alt+S` build the file you have open.

Full answers are in [`solutions/`](solutions/). Open one only after you've fixed the bug or are really stuck.

## Exercises

| # | Bug | Symptom | Main tools | Topic |
|---|---|---|---|---|
| [01](01_segfault_crash/) | NULL pointer | `Segmentation fault (core dumped)` | core dump + `gdb bt` | crashes |
| [02](02_hang_pipe/) | pipe never gets EOF | hangs, 0% CPU | `strace -f`, `/proc/PID/fd` | processes, pipes |
| [03](03_missing_config/) | wrong file path | `failed to initialize` | `strace -e trace=%file` | "why does it fail?" |
| [04](04_deadlock_threads/) | lock-order deadlock | hangs, 0% CPU | `gdb`: `thread apply all bt` | threads |
| [05](05_race_counter/) | data race | wrong total, different each run | ThreadSanitizer, `disassemble` | threads |
| [06](06_zombies/) | never calls `wait` | `<defunct>` processes | `ps`, `strace -f` | processes, signals |
| [07](07_interrupted_read/) | missing `SA_RESTART` | `Interrupted system call` | `strace` (`ERESTARTSYS` → `EINTR`) | signals |
| [08](08_exec_runs_twice/) | no exit after failed `exec` | output printed twice | `strace -f` | processes |
| [09](09_memory_corruption/) | buffer overflow | normal user becomes admin | gdb `watch` | memory, security |

## Setup

```bash
cd debug_practice
make            # builds every exercise as <name>.out with -g -O0 (debug info, no optimization)
make clean
```

Some things on Ubuntu need preparing first:

| Need | How |
|---|---|
| Core dumps (exercise 01) | `ulimit -c unlimited` in the same shell. Cores go to `/var/lib/apport/coredump/` |
| Attach to a running process (`strace -p`, `gdb -p`) | use `sudo`, or start the program under the tool. Ubuntu's `ptrace_scope=1` only allows attaching to your own children |
| ThreadSanitizer (exercise 05) | run with `setarch -R ./prog`, or it fails with "unexpected memory mapping" on this kernel |

## Method: say it out loud

The interview cares about **how** you investigate. For every exercise, practice saying:

1. **Symptom:** what exactly happens? (crash, hang, wrong output, error message, exit code)
2. **Classify:** crash → core/backtrace. Hang → what is each process/thread blocked in?
   Error → which syscall failed? Wrong result → watchpoints/sanitizers.
3. **Evidence:** the exact strace line or gdb output that proves the cause.
4. **Root cause:** one sentence, in terms of the code.
5. **Fix and verify:** change it, rebuild, show the symptom is gone.

Quick reference:

```bash
strace -f ./prog                    # follow children/threads
strace -f -e trace=%file ./prog     # only file syscalls
strace -Z ./prog                    # only failed syscalls
strace -f -tt -T -yy ./prog         # timestamps, time per call, what each fd is
sudo strace -p PID                  # attach to a running process

gdb ./prog core                     # open a core dump, then: bt, frame N, info locals, print x
gdb ./prog → run → Ctrl+C           # stop a hung program, then: info threads, thread apply all bt
watch var                           # stop when var changes
set follow-fork-mode child          # debug the child after fork
```

## Plan for the interview (Dec 7)

| Day | Exercises |
|---|---|
| Dec 4: processes | 02, 06, 08, 07 |
| Dec 5: threads | 04, 05 |
| Dec 6: crashes + real-world | 01, 03, 09, then redo the hardest ones without hints, explaining out loud |
