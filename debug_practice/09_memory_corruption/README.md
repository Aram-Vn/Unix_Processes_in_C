# 09 · Memory corruption: the accidental admin

**Skills:** gdb watchpoints, struct layout, buffer overflow (a real security bug)

## Bug report
> "Security issue: `./login.out visitor_x` prints `ACCESS: admin panel unlocked`. Only `root`
> should get that. `guest` and other short names work correctly."

## Run it
```bash
cd 09_memory_corruption
./login.out guest; ./login.out root; ./login.out visitor_x
```

## Your task
1. Find **which line of code** changes `is_admin` to non-zero, using gdb, not by guessing.
2. Explain the value it gets.
3. Fix it, and say why this kind of bug is a security problem (this is what CVEs are made of).
