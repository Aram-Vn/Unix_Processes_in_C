# 05 · Race condition: the wrong total

**Skills:** threads, shared data, data races, ThreadSanitizer

## Bug report
> "`hits` counts 1,000,000 hits in each of 4 threads. The total should be 4,000,000, but it's
> different every run and always too low."

## Run it
```bash
cd 05_race_counter
./hits.out; ./hits.out; ./hits.out
```

## Your task
1. Explain **why** the total is wrong and why it changes each run.
2. Prove it with a tool, not just by reading the code.
3. Fix it. Bonus: make it fast too.

This bug doesn't crash or hang, so strace shows nothing useful. You need a different tool.
