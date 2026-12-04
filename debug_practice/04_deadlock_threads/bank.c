#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

struct account
{
    const char *name;
    long balance;
    pthread_mutex_t lock;
};

static struct account alice = {"alice", 1000, PTHREAD_MUTEX_INITIALIZER};
static struct account bob = {"bob", 1000, PTHREAD_MUTEX_INITIALIZER};

static void audit_log(const struct account *from, const struct account *to, long amount)
{
    /* pretend to write an audit record somewhere slow */
    usleep(100 * 1000);
    (void)from; (void)to; (void)amount;
}

static void transfer(struct account *from, struct account *to, long amount)
{
    pthread_mutex_lock(&from->lock);
    audit_log(from, to, amount);
    pthread_mutex_lock(&to->lock);

    from->balance -= amount;
    to->balance += amount;

    pthread_mutex_unlock(&to->lock);
    pthread_mutex_unlock(&from->lock);
}

static void *alice_pays_bob(void *arg)
{
    (void)arg;
    for (int i = 0; i < 5; i++)
        transfer(&alice, &bob, 10);
    return NULL;
}

static void *bob_pays_alice(void *arg)
{
    (void)arg;
    for (int i = 0; i < 5; i++)
        transfer(&bob, &alice, 20);
    return NULL;
}

int main(void)
{
    printf("pid %d: starting transfers\n", getpid());
    fflush(stdout);

    pthread_t t1, t2;
    pthread_create(&t1, NULL, alice_pays_bob, NULL);
    pthread_create(&t2, NULL, bob_pays_alice, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("alice=%ld bob=%ld\n", alice.balance, bob.balance);
    return 0;
}
