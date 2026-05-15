#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PARTITIONS 5
#define PROCESSES  4

void first_fit(int* pro, int* mem) {
    printf("\n--- First Fit ---\n");
    int frag = 0;
    for (int i = 0; i < PROCESSES; i++) {
        int placed = 0;
        for (int j = 0; j < PARTITIONS; j++) {
            if (mem[j] >= pro[i]) {
                printf("Process %dK -> Partition %d (%dK), frag: %dK\n",
                       pro[i], j, mem[j], mem[j]-pro[i]);
                mem[j] -= pro[i];
                placed = 1;
                break;
            }
        }
        if (!placed)
            printf("Process %dK cannot be allocated\n", pro[i]);
    }
    for (int i = 0; i < PARTITIONS; i++) frag += mem[i];
    printf("Total fragmentation: %dK\n", frag);
}

void best_fit(int* pro, int* mem) {
    printf("\n--- Best Fit ---\n");
    int frag = 0;
    for (int i = 0; i < PROCESSES; i++) {
        int best = -1, best_diff = 1e9;
        for (int j = 0; j < PARTITIONS; j++) {
            if (mem[j] >= pro[i] && mem[j]-pro[i] < best_diff) {
                best_diff = mem[j]-pro[i];
                best = j;
            }
        }
        if (best == -1)
            printf("Process %dK cannot be allocated\n", pro[i]);
        else {
            printf("Process %dK -> Partition %d (%dK), frag: %dK\n",
                   pro[i], best, mem[best], mem[best]-pro[i]);
            mem[best] -= pro[i];
        }
    }
    for (int i = 0; i < PARTITIONS; i++) frag += mem[i];
    printf("Total fragmentation: %dK\n", frag);
}

void worst_fit(int* pro, int* mem) {
    printf("\n--- Worst Fit ---\n");
    int frag = 0;
    for (int i = 0; i < PROCESSES; i++) {
        int worst = -1, worst_diff = -1;
        for (int j = 0; j < PARTITIONS; j++) {
            if (mem[j] >= pro[i] && mem[j]-pro[i] > worst_diff) {
                worst_diff = mem[j]-pro[i];
                worst = j;
            }
        }
        if (worst == -1)
            printf("Process %dK cannot be allocated\n", pro[i]);
        else {
            printf("Process %dK -> Partition %d (%dK), frag: %dK\n",
                   pro[i], worst, mem[worst], mem[worst]-pro[i]);
            mem[worst] -= pro[i];
        }
    }
    for (int i = 0; i < PARTITIONS; i++) frag += mem[i];
    printf("Total fragmentation: %dK\n", frag);
}

int main() {
    int original[5] = {100, 500, 200, 300, 600};
    int pro[4]      = {212, 417, 112, 426};
    int mem[5];
    
    memcpy(mem, original, sizeof(original));
    first_fit(pro, mem);

    memcpy(mem, original, sizeof(original));
    best_fit(pro, mem);

    memcpy(mem, original, sizeof(original));
    worst_fit(pro, mem);

    return 0;
}