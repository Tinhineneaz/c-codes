#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define SIZE 16
#define NUM_THREADS 4

int array[SIZE] = {3, 7, 1, 44, 22, 9, 55, 13, 8, 100, 42, 6, 77, 31, 5, 19};
int target;
int found = 0;   
int found_index = -1;

typedef struct {
    int start;
    int end;
    int thread_num;
} ThreadData;

void* search(void* arg) {
    ThreadData* data = (ThreadData*)arg;

    for (int i = data->start; i < data->end; i++) {
        if (found) break;  
        if (array[i] == target) {
            found = 1;           
            found_index = i;
            printf("Thread %d found %d at index %d\n", data->thread_num, target, i);
        }
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];

    printf("Array: ");
    for (int i = 0; i < SIZE; i++) printf("%d ", array[i]);
    printf("\n");

    printf("Enter element to search: ");
    scanf("%d", &target);

    int chunk = SIZE / NUM_THREADS; 

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].start      = i * chunk;
        thread_data[i].end        = (i == NUM_THREADS - 1) ? SIZE : (i + 1) * chunk;
        thread_data[i].thread_num = i;

        pthread_create(&threads[i],NULL,search,(void*)&thread_data[i]);
        printf("Thread %d searching indices [%d, %d)\n", i, thread_data[i].start, thread_data[i].end);
    }

    for (int i = 0; i < NUM_THREADS; i++)
        pthread_join(threads[i], NULL);  

    if (found)
        printf("\nResult: %d found at index %d\n", target, found_index);
    else
        printf("\nResult: %d not found in array\n", target);

    return 0;
}