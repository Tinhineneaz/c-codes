#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
int x=0;
sem_t m;
void *thread(void *arg){
    sem_wait(&m);
    for(int i=0;i<5000;i++){
        x++;
    }
    sem_post(&m);
}
void main(){
    pthread_t t[3];
    // Semaphore m should be initialized by 1
    if(sem_init(&m,0,1)==-1){
        perror("Could not initialize m");
        exit(2);
    }
    for(int i=0;i<3;i++){
        pthread_create(&t[i], NULL, thread,NULL);
    }
    for(int i=0;i<3;i++){
        pthread_join(t[i],NULL);
    }
    printf("X=%d\n",x);
    exit(0);
}