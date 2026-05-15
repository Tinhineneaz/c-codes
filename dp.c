#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_PHILOSOPHERS 5

/* States */
#define THINKING 0
#define HUNGRY   1
#define EATING   2

/* ── Monitor state ─────────────────────────────────────────── */
int             state[NUM_PHILOSOPHERS];
pthread_mutex_t monitor_mutex;
pthread_cond_t  can_eat[NUM_PHILOSOPHERS];

/* ── Neighbor indices ──────────────────────────────────────── */
#define LEFT(i)  (((i) + NUM_PHILOSOPHERS - 1) % NUM_PHILOSOPHERS)
#define RIGHT(i) (((i) + 1) % NUM_PHILOSOPHERS)

/* ── test: grant eating rights if possible ─────────────────── */
/* Must be called while holding monitor_mutex                   */
static void test(int i)
{
    if (state[i] == HUNGRY &&
        state[LEFT(i)]  != EATING &&
        state[RIGHT(i)] != EATING)
    {
        state[i] = EATING;
        pthread_cond_signal(&can_eat[i]);
    }
}

/* ── Pickup_forks ──────────────────────────────────────────── */
void Pickup_forks(int philosopher_number)
{
    pthread_mutex_lock(&monitor_mutex);

    state[philosopher_number] = HUNGRY;
    printf("Philosopher %d is HUNGRY\n", philosopher_number);

    test(philosopher_number);

    /* Wait until both forks are available */
    while (state[philosopher_number] != EATING)
        pthread_cond_wait(&can_eat[philosopher_number], &monitor_mutex);

    printf("Philosopher %d is EATING\n", philosopher_number);

    pthread_mutex_unlock(&monitor_mutex);
}

/* ── Return_forks ──────────────────────────────────────────── */
void Return_forks(int philosopher_number)
{
    pthread_mutex_lock(&monitor_mutex);

    state[philosopher_number] = THINKING;
    printf("Philosopher %d is THINKING\n", philosopher_number);

    /* Wake neighbors who may now be able to eat */
    test(LEFT(philosopher_number));
    test(RIGHT(philosopher_number));

    pthread_mutex_unlock(&monitor_mutex);
}

/* ── Philosopher thread ────────────────────────────────────── */
void *philosopher(void *arg)
{
    int id = *(int *)arg;

    while (1) {
        /* Think */
        printf("Philosopher %d is THINKING\n", id);
        sleep((rand() % 3) + 1);

        /* Try to eat */
        Pickup_forks(id);
        sleep((rand() % 3) + 1);   /* Eat */
        Return_forks(id);
    }
    return NULL;
}

/* ── main ──────────────────────────────────────────────────── */
int main(void)
{
    pthread_t threads[NUM_PHILOSOPHERS];
    int       ids[NUM_PHILOSOPHERS];

    /* Initialize monitor */
    pthread_mutex_init(&monitor_mutex, NULL);
    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        state[i] = THINKING;
        pthread_cond_init(&can_eat[i], NULL);
    }

    /* Spawn philosophers */
    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, philosopher, &ids[i]);
    }

    /* Join (runs indefinitely) */
    for (int i = 0; i < NUM_PHILOSOPHERS; i++)
        pthread_join(threads[i], NULL);

    /* Cleanup */
    pthread_mutex_destroy(&monitor_mutex);
    for (int i = 0; i < NUM_PHILOSOPHERS; i++)
        pthread_cond_destroy(&can_eat[i]);

    return 0;
}