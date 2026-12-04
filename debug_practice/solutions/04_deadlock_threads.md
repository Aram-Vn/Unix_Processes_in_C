# Solution: 04 deadlock

## Find it
```
(gdb) thread apply all bt
Thread 3 (LWP 99554):
#3  ___pthread_mutex_lock (mutex=0x555555558030 <alice+16>)
#4  transfer (from=<bob>, to=<alice>, amount=20) at bank.c:26
Thread 2 (LWP 99553):
#3  ___pthread_mutex_lock (mutex=0x555555558070 <bob+16>)
#4  transfer (from=<alice>, to=<bob>, amount=10) at bank.c:26

(gdb) p alice.lock.__data.__owner
$1 = 99553          <- thread 2 holds Alice
(gdb) p bob.lock.__data.__owner
$2 = 99554          <- thread 3 holds Bob
```
- Thread 2 holds **Alice** and waits for **Bob**.
- Thread 3 holds **Bob** and waits for **Alice**.

That is a **lock-order deadlock**: `transfer()` locks `from` first, so two transfers in opposite
directions take the same two locks in opposite order. `audit_log()`'s sleep between the two locks
makes it happen every time; in real code it happens randomly.

In strace (`strace -f`), both threads end in `futex(..., FUTEX_WAIT_PRIVATE, 2, NULL` and never return.

## Fix
Always take locks in **one global order**, for example by address:
```c
struct account *first  = from < to ? from : to;
struct account *second = from < to ? to : from;
pthread_mutex_lock(&first->lock);
audit_log(from, to, amount);
pthread_mutex_lock(&second->lock);
...
pthread_mutex_unlock(&second->lock);
pthread_mutex_unlock(&first->lock);
```
Result: `alice=1050 bob=950`. (Alice sends 5×10, Bob sends 5×20.)
