# strace colors for VS Code and Vim

Syntax colors for `strace` output, the same in VS Code and Vim, plus VS Code tasks for strace and gdb.

| VS Code | Vim |
|---|---|
| ![VS Code](images/vscode_all_types.png) | ![Vim](images/vim_all_types.png) |

## Install

```bash
# VS Code: extension, colors and the Ctrl+Alt+S shortcut (for all projects)
./vscode_config/install.sh

# ...and also add strace/gdb tasks to a project and color its *.log files as strace
./vscode_config/install.sh /path/to/project

# Vim: ~/.vim/syntax, ~/.vim/ftdetect and a marked block in ~/.vimrc
./vim_config/install.sh
```

Both scripts can be run again safely. The VS Code script backs up `settings.json` and `keybindings.json` before changing them. If your `settings.json` has comments or trailing commas, it stops without changing anything; copy the entries from `vscode_config/settings.json` yourself. After installing, run **Developer: Reload Window** in VS Code.

Which files get colored:

- **VS Code:** `*.strace`, any file whose first line is `execve("...`, and `*.log` in projects set up with the script.
- **Vim:** `*.strace`, and `*.log` files whose first line is `execve("...`.

## Colors

| Type | Color | Example |
|---|---|---|
| Syscall name | bold yellow `#FFD75F` | `openat(...)`, `syscall_0xbad(...)` |
| Number | white `#E6E6E6` | `8192`, `= 3` |
| Address or hex value | gray `#8A8A8A` | `0x7ffd2c09cca0` |
| String | orange `#CE9178` | `"/etc/ld.so.cache"` |
| Escape in a string | tan `#D7BA7D` | `\0`, `\177`, `\x2f` |
| Flag or constant | blue `#4FC1FF` | `O_RDONLY\|O_CLOEXEC`, `AT_FDCWD` |
| Struct field name | light blue `#9CDCFE` | `st_mode=`, `si_pid=` |
| What an fd points to (`-y`, `-yy`) | italic cyan `#5FAFAF` | `3</etc/passwd>`, `4<TCP:[...]>` |
| Signal | purple `#C586C0` | `--- SIGCHLD {...} ---`, `[CHLD TTOU]`, `stopped by SIGSTOP` |
| Interrupted, unfinished or no result | bright orange `#FF9E3B` | `= ? ERESTARTSYS`, `<unfinished ...>`, `<... read resumed>` |
| Error | red `#F44747` | `= -1 ENOENT (No such file or directory)` |
| Process died or failed | red `#F44747` | `+++ killed by SIGINT +++`, `+++ exited with 3 +++` |
| Process exited OK | green `#6A9955` | `+++ exited with 0 +++` |
| PID (`-f`) | bold teal `#4EC9B0` | `[pid 1234]`, `1234`, `1234<python3>` (`-Y`) |
| Timestamp (`-t`, `-tt`, `-ttt`, `-r`) | blue-gray `#7F8FBF` | `21:18:32.452833` |
| Time spent in the syscall (`-T`) | light green `#A5D75F` | `<0.000018>` |
| Instruction pointer (`-i`) | dark blue-gray `#5F6F8F` | `[00007f98644709bb]` |
| Comment or note | green `#6A9955` | `/* 92 vars */`, `(Timeout)`, `strace: Process 42 attached` |
| Stack trace (`-k`) | italic brown `#A08060` | ` > /usr/lib/.../libc.so.6(read+0x14)` |
| Fault injected by strace | bold underlined pink `#FF5FD7` | `(INJECTED)`, `(DELAYED)` |
| Data dump (`-e read=`, `-e write=`) | gray offset, white hex, orange text | ` \| 00000  7f 45 4c 46 ...  .ELF... \|` |
| Summary table (`-c`, `-C`, `-U`) | green header, yellow syscalls, red error counts | `5.95  0.000086  21  4  3 read` |

## Example

From `strace -f` on a program where the parent waits on a pipe and the child exits with status 3 (see `example.strace` for every type):

```
pipe2([3, 4], 0)                        = 0
clone(child_stack=NULL, flags=CLONE_CHILD_CLEARTID|CLONE_CHILD_SETTID|SIGCHLD, child_tidptr=0x7cc81b3a8a10) = 36197
access("/etc/ld.so.preload", R_OK)      = -1 ENOENT (No such file or directory)
read(3, 0x7ffddf0bbed0, 4)              = ? ERESTARTSYS (To be restarted if SA_RESTART is set)
--- SIGCHLD {si_signo=SIGCHLD, si_code=CLD_EXITED, si_pid=36197, si_uid=1000, si_status=3, si_utime=0, si_stime=0} ---
--- SIGINT {si_signo=SIGINT, si_code=SI_KERNEL} ---
+++ killed by SIGINT +++
```

How it is colored:

- `pipe2`, `clone`, `access`, `read`: yellow (syscall).
- `CLONE_CHILD_CLEARTID`, `R_OK`, `CLD_EXITED`: blue (constant). `SIGCHLD` inside the flags: purple, because it is a signal number, not a flag.
- `0x7cc81b3a8a10`: gray (address). `36197`: white (number). `"/etc/ld.so.preload"`: orange (string).
- `-1 ENOENT (No such file or directory)`: red (error).
- `? ERESTARTSYS`: bright orange (a signal interrupted `read`; the kernel restarts it).
- `--- SIGCHLD {...} ---` and `--- SIGINT ...`: purple (signal delivered).
- `+++ killed by SIGINT +++`: red (the process died).

## One file per process: `strace-ff.sh`

`strace -ff -o tr ./prog` writes `tr.<PID>` files, so they get no colors, and you can't tell which
process is which. This script runs it and names each file after the program that process ran:

```bash
../strace_conf/strace-ff.sh ./a.out
../strace_conf/strace-ff.sh -yy -e trace=pipe2,dup2,close,execve,wait4 -- ./a.out   # strace options before --
```
```
PID    program          how it ended             file
86554  p.out            killed by SIGINT         trace.86554.p.out.strace
    86555  ping             exited with 2            trace.86555.ping.strace
    86556  grep             killed by SIGINT         trace.86556.grep.strace
```
- Indentation shows parent → child (found from each process's `clone`/`fork` result).
- A child that never called `exec` is named after its parent, e.g. `p.out-child`.
- Ctrl+C on a hung program still saves the files.
- Old `trace.*.strace` files are deleted first. Use `PREFIX=name` to keep several runs.

## VS Code tasks (after `install.sh /path/to/project`)

Open any `.c` file, then:

| Action | How |
|---|---|
| Build with debug info (`dbg.out`) | `Ctrl+Shift+B` |
| strace, startup noise hidden, writes `trace.strace` | `Ctrl+Alt+S` |
| strace with timestamps and durations, or a summary | **Tasks: Run Task** → `strace: full` / `strace: summary` |
| gdb following the parent or child after `fork`, or attach | `F5`, then pick in **Run and Debug** |

## Files

```
strace_conf/
├── README.md
├── strace-ff.sh              one trace file per process, named by program
├── example.strace            one line of each output type
├── images/                   screenshots
├── vscode_config/
│   ├── install.sh
│   ├── extension/            the syntax extension (package.json + grammar)
│   ├── settings.json         colors, merged into your user settings
│   ├── keybindings.json      Ctrl+Alt+S → strace: focused
│   ├── tasks.json            build + strace tasks (copied to a project)
│   └── launch.json           gdb configs (copied to a project)
└── vim_config/
    ├── install.sh
    ├── vimrc                 block added to ~/.vimrc
    ├── syntax/strace.vim     rules and colors
    └── ftdetect/strace.vim   which files count as strace
```

To change a color, edit it in both `vscode_config/settings.json` and `vim_config/syntax/strace.vim`, then run the install scripts again.
