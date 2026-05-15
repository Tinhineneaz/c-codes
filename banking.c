#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
int balance = 0;
pthread_mutex_t lock;
void* deposit(void *arg)
{
    pthread_mutex_lock(&lock);
int i;
for(i=0; i<1e7; i++)
++balance;
pthread_mutex_unlock(&lock);
return NULL;
}
void* withdraw(void *arg)
{
    pthread_mutex_lock(&lock);
int i;
for(i=0; i<1e7; i++)
--balance;
pthread_mutex_unlock(&lock);
return NULL;
}
int main()
{
pthread_t t1, t2; 
if(pthread_mutex_init(&lock, NULL)!=0){
    printf("\n mutex init failed\n");
    return 1;
}
pthread_create(&t1, NULL, deposit, NULL);
pthread_create(&t2, NULL, withdraw, NULL);
pthread_join(t1, NULL);
pthread_join(t2, NULL);
printf("all done: balance = %d\n", balance);
pthread_mutex_destroy(&lock);
return 0;
}