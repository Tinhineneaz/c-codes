#include <stdio.h>

struct pcb {
    int id;
    int bt;
    int remaining_bt;
    int wt;
    int tt;
    int slices; 
};

int main() {
    int n, q;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    printf("Enter the time quantum: ");
    scanf("%d", &q);

    struct pcb p[n];

    for (int i = 0; i < n; i++) {
        p[i].id = i;
        printf("Enter burst time for P%d: ", i);
        scanf("%d", &p[i].bt);
        p[i].remaining_bt = p[i].bt;
        p[i].wt = 0;
        p[i].tt = 0;
        p[i].slices = p[i].bt / q + (p[i].bt % q != 0);
    }

    // print number of slices per process
    printf("\nProcess\tBurst\tSlices needed\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\n", p[i].id, p[i].bt, p[i].slices);

    // Gantt chart storage
    int gantt_proc[100];
    int gantt_time[101];
    int g = 0;
    gantt_time[0] = 0;

    int time = 0;
    int done = 0;

    // Round Robin loop
    while (done < n) {
        for (int i = 0; i < n; i++) {
            if (p[i].remaining_bt > 0) {
                gantt_proc[g] = i;
                if (p[i].remaining_bt > q) {
                    time += q;
                    p[i].remaining_bt -= q;
                } else {
                    time += p[i].remaining_bt;
                    p[i].remaining_bt = 0;
                    p[i].tt = time;           
                    p[i].wt = p[i].tt - p[i].bt; 
                }
                gantt_time[++g] = time;
            }
        }
        // count finished processes
        for (int i = 0; i < n; i++)
            if (p[i].remaining_bt == 0) done++;
    }

    // print results
    printf("\nProcess\tBurst\tWaiting\tTurnaround\n");
    float avgwt = 0, avgtt = 0;
    for (int i = 0; i < n; i++) {
        avgwt += p[i].wt;
        avgtt += p[i].tt;
        printf("P%d\t%d\t%d\t%d\n", p[i].id, p[i].bt, p[i].wt, p[i].tt);
    }

    printf("\nAverage Waiting Time: %.2f\n", avgwt / n);
    printf("Average Turnaround Time: %.2f\n", avgtt / n);

    // Gantt chart
    printf("\nGantt Chart:\n|");
    for (int i = 0; i < g; i++)
        printf(" P%d |", gantt_proc[i]);
    printf("\n%d", gantt_time[0]);
    for (int i = 1; i <= g; i++)
        printf("    %d", gantt_time[i]);
    printf("\n");

    return 0;
}