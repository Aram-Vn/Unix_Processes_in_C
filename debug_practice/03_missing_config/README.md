# 03 · "failed to initialize": the useless error message

**Skills:** `strace -e trace=%file`, finding which file a program wants

## Bug report
> "`greeter` should print a greeting from its config file. It only says
> `greeter: failed to initialize` and exits with code 2. The config file **is** there: `conf/greeter.conf`."

## Run it
```bash
cd 03_missing_config
./greeter.out; echo "exit code: $?"
```

## Your task
1. **Without reading the source first**, find out exactly what the program tried to do and why it failed.
2. Fix it. Then improve the error message so the next person doesn't need strace.

This is the most common real-world use of strace: a program fails with a vague message, and the
syscalls show what it actually tried.
