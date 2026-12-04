# Solution: 01 segfault

## Find it
```
$ gdb ./wordstat.out /var/lib/apport/coredump/core._home_..._wordstat_out...
Program terminated with signal SIGSEGV, Segmentation fault.
#0  __strlen_avx2 () at ../sysdeps/x86_64/multiarch/strlen-avx2.S:76
#1  print_stats (line_no=3, word=0x0) at 01_segfault_crash/wordstat.c:37
#2  main (argc=1, argv=...) at 01_segfault_crash/wordstat.c:56
```
- Frame `#0` is inside libc (`strlen`). That's where it crashed, not where the bug is.
- Frame `#1` already shows the cause: `word=0x0`, on **line 3** of the input.
- Line 3 of `poem.txt` is **empty**. `longest_word()` finds no word and returns `NULL`, `main`
  passes it to `print_stats`, and `strlen(NULL)` reads address 0 → `SIGSEGV`.

## Fix
`longest_word()` documents returning `NULL` for "no word", so the caller must check:
```c
char *word = longest_word(line);
if (word == NULL)
{
    printf("line %2d: (empty)\n", line_no);
    continue;
}
print_stats(line_no, word);
```

## What to say in the interview
"The crashing frame was in libc, so I walked up the stack to my first frame. The arguments showed
`word=0x0` for line 3. The input showed that line is empty, so the bug is a missing NULL check
for a documented return value, not a libc problem."
