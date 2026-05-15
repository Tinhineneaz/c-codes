#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
int x=0;
sem_t s[3];
void *thread1(void *arg){
    int i=(int)(long)arg;
    printf("Thread T%d is executing\n",i);
    sem_post(&s[0]);
}
void *thread2(void *arg){
    int i=(int)(long)arg;
    printf("Thread T%d is executing\n",i);
    sem_post(&s[1]);
}
void *thread3(void *arg){
    int i=(int)(long)arg;
    printf("Thread T%d is executing\n",i);
    sem_post(&s[2]);
}
void *thread4(void *arg){
    int i=(int)(long)arg;
    sem_wait(&s[0]);
    printf("Thread T%d is executing\n",i);
    sem_post(&s[1]);
}
void *thread5(void *arg){
    int i=(int)(long)arg;
    sem_wait(&s[1]);
    sem_wait(&s[1]);
    printf("Thread T%d is executing\n",i);
    sem_post(&s[2]);
}
void *thread6(void *arg){
    int i=(int)(long)arg;
    sem_wait(&s[2]);
    sem_wait(&s[2]);
    printf("Thread T%d is executing\n",i);
}
void main(){
    pthread_t t[6];
    // Semaphore m should be initialized by 1
    for(int i=0;i<3;i++){
    if(sem_init(&s[i],0,0)==-1){
        perror("Could not initialize m");
        exit(2);
    }}
    void *(*thread[6])(void *) = {
        thread1, thread2, thread3, thread4, thread5, thread6
    };
    for(int i=0;i<6;i++){
        pthread_create(&t[i], NULL, thread[i],(void*)(long)(i+1));
    }
    for(int i=0;i<6;i++){
        pthread_join(t[i],NULL);
    }
    for(int i=0;i<3;i++){
        sem_destroy(&s[i]);
    }
    exit(0);
}