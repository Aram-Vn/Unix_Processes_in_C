# Unix Processes in C

My implementations of the lessons from the YouTube playlist
[**Unix Processes in C**](https://www.youtube.com/playlist?list=PLfqABt5AS4FkW5mOn2Tn9ZZLLDwA3kZUY):
`fork`, `exec`, `wait`, pipes and signals, each studied with **strace** and **gdb**.

![strace output of a lesson, colored in VS Code](strace_conf/images/vscode_real_trace.png)

## Lessons

Each folder is one lesson from the playlist.

| # | Lesson |
|---|---|
| 10 | [Two-way communication between processes (pipes)](10_Two_way_communication_between_processes_pipes/) |
| 11 | [Executing commands in C](11_Executing_commands_in_C/) |
| 12 | [Getting the exit status code in C](12_Getting_exit_status_code_in_C/) |
| 13 | [How to execute another program in C (using exec)](13_How_to_execute_another_program_in_C__using_exec/) |
| 14 | [Redirecting standard output in C](14_Redirecting_standard_output_in_C/) |
| 16 | [Short introduction to signals in C](16_Short_introduction_to_signals_in_C/) |
| 17 | [Stopping and continuing the execution of a process](17_Stopping_and_continuing_the_execution_of_a_process/) (`SIGSTOP` / `SIGCONT`) |
| 18 | [Background and foreground processes](18_Background_and_foreground_processes/) (with [notes](18_Background_and_foreground_processes/Background_and_foreground_processes.md)) |
| 19 | [Handling signals](19_Handling_signals/) |
| 20 | [Communicating between processes using signals](20_Communicating_between_processes_using_signals/) |
| 21 | [How to send an array through a pipe](21_How_to_send_an_array_through_a_pipe/) |
| 22 | [How to send a string through a pipe](22_How_to_send_a_string_through_a_pipe/) (with a strace log) |

## Build and run

Each folder has one `.c` file:

```bash
cd 22_How_to_send_a_string_through_a_pipe
gcc -g -Wall -Wextra *.c -o dbg.out
./dbg.out
```

Binaries (`*.out`) are ignored by git.

## Tracing with strace

strace shows every system call a program makes, which makes `fork`, pipes and signals visible.

```bash
strace -f -o trace.strace ./dbg.out      # -f also traces the child after fork()
strace -f -yy -tt -T ./dbg.out           # + what each fd is, timestamps, time per call
strace -c ./dbg.out                      # summary: count, time and errors per syscall
```

Example from lesson 22: the parent waits on a pipe, a signal interrupts the read, the child exits with status 3,
and then Ctrl+C kills the parent:

```
pipe2([3, 4], 0)                        = 0
clone(child_stack=NULL, flags=CLONE_CHILD_CLEARTID|CLONE_CHILD_SETTID|SIGCHLD, child_tidptr=0x7cc81b3a8a10) = 36197
read(3, 0x7ffddf0bbed0, 4)              = ? ERESTARTSYS (To be restarted if SA_RESTART is set)
--- SIGCHLD {si_signo=SIGCHLD, si_code=CLD_EXITED, si_pid=36197, si_uid=1000, si_status=3, si_utime=0, si_stime=0} ---
+++ killed by SIGINT +++
```

## strace colors for VS Code and Vim

[`strace_conf/`](strace_conf/) colors strace output so each part of a line is easy to tell apart:
syscalls, flags, strings, errors, signals, PIDs, timestamps and more, 22 types in all.
The same colors work in VS Code and Vim.

| VS Code | Vim |
|---|---|
| ![VS Code](strace_conf/images/vscode_all_types.png) | ![Vim](strace_conf/images/vim_all_types.png) |

Install:

```bash
./strace_conf/vscode_config/install.sh .   # VS Code: extension, colors, shortcut, + tasks for this project
./strace_conf/vim_config/install.sh        # Vim
```

The colors table, an annotated example and details of each script are in [strace_conf/README.md](strace_conf/README.md).

## Debugging practice

[`debug_practice/`](debug_practice/) has 9 broken programs (segfault, hanging pipe, deadlock, race condition,
zombies, `EINTR`, failed `exec`, buffer overflow, missing config file) to find and fix with strace and gdb.
Each has a bug report, hints and a full solution.

## VS Code shortcuts (strace and gdb)

With any lesson's `.c` file open:

| Action | Shortcut |
|---|---|
| Build with debug info (`dbg.out`) | `Ctrl+Shift+B` |
| Run strace and open the colored `trace.strace` | `Ctrl+Alt+S` |
| Other strace modes (`full`, `summary`) | `Ctrl+Shift+P` → **Tasks: Run Task** |
| Debug with gdb, following the parent or the child after `fork` | `F5` |

Handy gdb commands for processes:

```
set follow-fork-mode child     # debug the child after fork() instead of the parent
set detach-on-fork off         # keep both processes under gdb
info inferiors                 # list the processes gdb controls
bt                             # where am I (backtrace)
```
