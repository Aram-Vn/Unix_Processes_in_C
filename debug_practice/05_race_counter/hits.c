#include <stdio.h>
#include <pthread.h>

#define THREADS 4
#define HITS_PER_THREAD 1000000

static long total_hits = 0;

static void *record_hits(void *arg)
{
    (void)arg;
    for (int i = 0; i < HITS_PER_THREAD; i++)
        total_hits++;
    return NULL;
}

int main(void)
{
    pthread_t threads[THREADS];
    for (int i = 0; i < THREADS; i++)
        pthread_create(&threads[i], NULL, record_hits, NULL);
    for (int i = 0; i < THREADS; i++)
        pthread_join(threads[i], NULL);

    long expected = (long)THREADS * HITS_PER_THREAD;
    printf("expected %ld hits, counted %ld%s\n", expected, total_hits,
           total_hits == expected ? "" : "  <-- WRONG");
    return total_hits == expected ? 0 : 1;
}
