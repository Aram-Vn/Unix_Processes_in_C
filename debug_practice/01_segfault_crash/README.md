# 01 · Segfault: the crash report

**Skills:** core dumps, `gdb` backtrace, `frame`, `print`

## Bug report
> "`wordstat` prints the longest word of each line of a text file. It works on most files, but
> on `poem.txt` it prints two lines and then dies with `Segmentation fault (core dumped)`."

## Run it
```bash
make                     # from debug_practice/
cd 01_segfault_crash
./wordstat.out           # reads poem.txt
```

## Your task
1. Find the **exact line** that crashes and the **value** that causes it, using the **core dump**
   (as if the crash happened on a server and you only got the core file).
2. Explain why that value appears for this input only.
3. Fix it, rebuild, and check that every line of `poem.txt` is handled.

## Getting a core dump on Ubuntu
```bash
ulimit -c unlimited      # this shell only; the default limit is 0 (no core)
./wordstat.out
ls -t /var/lib/apport/coredump/ | head -1     # Ubuntu's apport saves cores here
gdb ./wordstat.out /var/lib/apport/coredump/<that file>
```
