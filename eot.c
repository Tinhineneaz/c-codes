#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
int even(void* arg){
    int N=(int)arg;
    printf("even numbers:");
    for(int i=0; i<N;i++){
        if(i%2==0){
            printf("%d,",i);
        }
    }
    printf("\n");
    pthread_exit(NULL);
}
int odd(void* arg){
    int N =(int)arg;
    printf("even numbers:");
    for(int i=0; i<N;i++){
        if(i%2!=0){
            printf("%d,",i);
        }
    }
    printf("\n");
    pthread_exit(NULL);
}
int main(){
    printf("Enter a number:");
    int N;
    scanf("%d",&N);
    pthread_t t1,t2;
    pthread_create(&t1,NULL,even,(void*)N);
    pthread_create(&t1,NULL,odd,(void*)N);
    pthread_join(t1,NULL);
    pthread_join(t2, NULL);
}