# 08 · Commands run twice

**Skills:** `fork` + `exec`, what happens when `exec` fails, `strace -f`

## Bug report
> "`runner` runs 4 commands one after another. Step 3 is broken, which is fine, but then
> `step 4` and `all 4 commands finished` are printed **twice**, and no error is shown for step 3."

## Run it
```bash
cd 08_exec_runs_twice
./runner.out
```

## Your task
1. Show with strace what happens to the process that should run step 3.
2. Explain why step 4 runs twice.
3. Fix it. Bonus: print a useful error for step 3 and use the conventional exit code.
