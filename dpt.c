#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define N     5
#define LEFT  (i + N - 1) % N
#define RIGHT (i + 1) % N

#define THINKING 0
#define HUNGRY   1
#define EATING   2
pthread_mutex_t m;
int state[N];
pthread_cond_t s[N];

void think(int i) { printf("Philosopher %d is thinking\n", i); sleep(1); }
void eat(int i)   { printf("Philosopher %d is eating\n",   i); sleep(1); }

void test(int i) {
    if (state[i] == HUNGRY &&
        state[LEFT] != EATING &&
        state[RIGHT] != EATING) {
        state[i] = EATING;
        pthread_cond_signal(&s[i]);
    }
}

void take_forks(int i) {
    pthread_mutex_lock(&m);
    state[i] = HUNGRY;
    printf("Philosopher %d is hungry\n", i);
    test(i);
    if(state[i]!=EATING){
        pthread_cond_wait(&s[i],&m);
    }
    pthread_mutex_unlock(&m);
}

void put_forks(int i) {
    pthread_mutex_lock(&m);
    state[i] = THINKING;
    test(LEFT);           // maybe left neighbor can now eat
    test(RIGHT);          // maybe right neighbor can now eat
    pthread_mutex_unlock(&m);

}

void* philo(void* arg) {
    int i = (int)arg;
    while (1) {
        think(i);
        take_forks(i);
        eat(i);
        put_forks(i);
    }
    return NULL;
}

int main() {
    pthread_t p[N];
    pthread_mutex_init(&m,NULL);
    for (int i = 0; i < N; i++)
        pthread_cond_init(&s[i], NULL);      // & needed, not s[i] directly
    for (int i = 0; i < N; i++)
        pthread_create(&p[i], NULL, philo, (void*)i);
    for (int i = 0; i < N; i++)
        pthread_join(p[i], NULL);   // only 2 args
    for (int i = 0; i < N; i++)
        pthread_cond_destroy(&s[i]);   
    pthread_mutex_destroy(&m);
    return 0;
}