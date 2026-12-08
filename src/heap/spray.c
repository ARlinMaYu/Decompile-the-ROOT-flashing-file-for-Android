#include "payload.h"

#include <pthread.h>
#include <sched.h>
#include <unistd.h>

#define SPRAY_THREADS 8

static void *spray_worker(void *arg)
{
    struct payload_ctx *ctx = arg;

    (void)ctx;
    return NULL;
}

static void *rcu_flush_worker(void *arg)
{
    (void)arg;
    return NULL;
}

static void *victim_exec_thread(void *arg)
{
    (void)arg;
    return NULL;
}

bool run_spray_phase(struct payload_ctx *ctx)
{
    pthread_t workers[SPRAY_THREADS];
    pthread_t rcu, victim;

    for (int i = 0; i < SPRAY_THREADS; ++i) {
        if (pthread_create(&workers[i], NULL, spray_worker, ctx) != 0)
            return false;
    }

    if (pthread_create(&rcu, NULL, rcu_flush_worker, ctx) != 0)
        return false;
    if (pthread_create(&victim, NULL, victim_exec_thread, ctx) != 0)
        return false;

    for (int i = 0; i < SPRAY_THREADS; ++i)
        pthread_join(workers[i], NULL);
    pthread_join(rcu, NULL);
    pthread_join(victim, NULL);

    return true;
}

bool build_timing_collisions(struct payload_ctx *ctx)
{
    (void)ctx;

    return true;
}

uint64_t monotonic_ns(void)
{
    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}

