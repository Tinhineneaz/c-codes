#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>

int arr[10]  = {1, 56, 78, 90, 78, 97, 2, 12, 14, 50};
int arrr[10] = {0};  // final merged array

// Sort each half using bubble sort
void bubble_sort(int start, int end) {
    for (int i = start; i <= end; i++)
        for (int j = start; j < end - (i - start); j++)
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j]   = arr[j+1];
                arr[j+1] = temp;
            }
}

void *Sort(void *param) {
    int i = (int)(long)param;
    if (i == 0)
        bubble_sort(0, 4);   // first half
    else
        bubble_sort(5, 9);   // second half
    return NULL;
}

void *Merge(void *param) {
    int i = 0, j = 5, k = 0;
    while (i < 5 && j < 10)
        arrr[k++] = (arr[i] <= arr[j]) ? arr[i++] : arr[j++];
    while (i < 5)  arrr[k++] = arr[i++];
    while (j < 10) arrr[k++] = arr[j++];
    return NULL;
}

int main() {
    pthread_t t[2], t3;

    // Create both sorting threads
    for (int i = 0; i < 2; i++)
        pthread_create(&t[i], NULL, Sort, (void*)(long)i);

    // Wait for both to finish
    for (int i = 0; i < 2; i++)
        pthread_join(t[i], NULL);

    // Merge
    pthread_create(&t3, NULL, Merge, NULL);
    pthread_join(t3, NULL);

    // Print result
    printf("Sorted array: ");
    for (int i = 0; i < 10; i++)
        printf("%d ", arrr[i]);
    printf("\n");

    return 0;
}