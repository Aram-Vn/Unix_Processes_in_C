# Solution: 05 race

## Prove it
```
$ gcc -g -fsanitize=thread hits.c -o tsan.out && setarch -R ./tsan.out
WARNING: ThreadSanitizer: data race
    #0 record_hits hits.c:13
SUMMARY: ThreadSanitizer: data race hits.c:13 in record_hits
```
`total_hits++` (line 13) compiles to three steps: load from memory, add 1, store. Two threads can
interleave them:
```
thread A: load 100         thread B: load 100
thread A: store 101        thread B: store 101     -> one hit lost
```
The result depends on timing, so it changes every run.

## Fix 1: mutex (correct, but slow because it locks 4 million times)
```c
pthread_mutex_lock(&hits_lock);
total_hits++;
pthread_mutex_unlock(&hits_lock);
```

## Fix 2: atomic (correct and much faster)
```c
#include <stdatomic.h>
static atomic_long total_hits = 0;
...
atomic_fetch_add(&total_hits, 1);
```

## Fix 3: fastest: no sharing in the loop
Each thread counts into a local variable and adds it to the total **once** at the end (under a lock or atomically).

Why `setarch -R`: TSan needs a fixed memory layout. Newer kernels randomize addresses more than
this TSan version expects; `setarch -R` disables randomization for that one run.
