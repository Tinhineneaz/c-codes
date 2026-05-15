#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

pthread_mutex_t lock;

typedef struct {
    double *a;
    double *b;
    double sum;      // Fix 1: removed invalid in-struct initialization (sum=0)
    int veclen;
} DOTDATA;

#define VECLEN 100
DOTDATA dotstr;

// Fix 2: correct signature — must accept (void *arg)
void *dotprod(void *arg) {
    int start, end, i;
    double mysum, *x, *y;

    // Fix 3: retrieve thread index from argument instead of uninitialized i
    int id = *((int *)arg);

    start = id * (dotstr.veclen / 4);        // Fix 4: correct start offset
    end   = start + (dotstr.veclen / 4);     // Fix 5: correct end offset

    x = dotstr.a;
    y = dotstr.b;
    mysum = 0;

    for (i = start; i < end; i++) {
        mysum += (x[i] * y[i]);
    }

    pthread_mutex_lock(&lock);
    dotstr.sum += mysum;
    pthread_mutex_unlock(&lock);

    return NULL;
}

int main(int argc, char *argv[]) {
    int i, len;
    double *a, *b;

    len = VECLEN;
    a = (double*) malloc(len * sizeof(double));
    b = (double*) malloc(len * sizeof(double));

    for (i = 0; i < len; i++) {
        a[i] = 1;
        b[i] = a[i];
    }

    dotstr.veclen = len;
    dotstr.a = a;
    dotstr.b = b;
    dotstr.sum = 0;

    pthread_t t[4];
    int ids[4];   // Fix 6: allocate thread IDs to pass as arguments

    if (pthread_mutex_init(&lock, NULL) != 0) {
        printf("\nMutex init failed\n");
        return 1;
    }

    for (int j = 0; j < 4; j++) {
        ids[j] = j;
        pthread_create(&t[j], NULL, &dotprod, &ids[j]);  // Fix 7: pass id as arg
    }

    for (int j = 0; j < 4; j++) {
        pthread_join(t[j], NULL);   // Fix 8: pass t[j] directly, not &t[j]
    }

    printf("Sum = %f\n", dotstr.sum);

    free(a);
    free(b);
    pthread_mutex_destroy(&lock);
    return 0;
}