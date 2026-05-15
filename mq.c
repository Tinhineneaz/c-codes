#include <stdio.h>

#define MAX 10

struct pcb {
    int id;
    int bt;
    int remaining_bt;
    int arrival;
    int queue;
    int wt;
    int tt;
    int done;
};

int gantt_proc[200];
int gantt_time[201];
int g = 0;

int main() {
    int n, q;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    printf("Enter the time quantum for Queue 1 (RR): ");
    scanf("%d", &q);

    struct pcb p[MAX];

    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        p[i].wt = 0;
        p[i].tt = 0;
        p[i].done = 0;
        printf("\nProcess P%d:\n", i + 1);
        printf("  Enter burst time: ");
        scanf("%d", &p[i].bt);
        p[i].remaining_bt = p[i].bt;
        printf("  Enter arrival time: ");
        scanf("%d", &p[i].arrival);
        printf("  Enter the type of process (1=system, 2=user): ");
        scanf("%d", &p[i].queue);
    }

    int time = 0;
    int completed = 0;

    gantt_time[0] = 0;

    while (completed < n) {

        // check if any Queue 1 process is ready
        int q1_ready = 0;
        for (int i = 0; i < n; i++)
            if (p[i].queue == 1 && p[i].done == 0 && p[i].arrival <= time)
                q1_ready = 1;

        if (q1_ready) {
            // run one round of RR on Queue 1
            for (int i = 0; i < n; i++) {
                if (p[i].queue == 1 && p[i].done == 0 && p[i].arrival <= time) {
                    gantt_proc[g] = p[i].id;

                    if (p[i].remaining_bt > q) {
                        time += q;
                        p[i].remaining_bt -= q;
                    } else {
                        time += p[i].remaining_bt;
                        p[i].remaining_bt = 0;
                        p[i].tt = time - p[i].arrival;
                        p[i].wt = p[i].tt - p[i].bt;
                        p[i].done = 1;
                        completed++;
                    }
                    gantt_time[++g] = time;
                }
            }
        } else {
            // run Queue 2 (FCFS) one unit at a time
            // stop if a Queue 1 process arrives
            int ran = 0;
            for (int i = 0; i < n; i++) {
                if (p[i].queue == 2 && p[i].done == 0 && p[i].arrival <= time) {
                    gantt_proc[g] = p[i].id;
                    ran = 1;

                    while (p[i].remaining_bt > 0) {
                        // check if Queue 1 process arrives
                        int preempt = 0;
                        for (int j = 0; j < n; j++) {
                            if (p[j].queue == 1 && p[j].done == 0 && p[j].arrival <= time) {
                                preempt = 1;
                                break;
                            }
                        }
                        if (preempt) {
                            gantt_time[++g] = time;
                            break;
                        }
                        time++;
                        p[i].remaining_bt--;

                        if (p[i].remaining_bt == 0) {
                            p[i].tt = time - p[i].arrival;
                            p[i].wt = p[i].tt - p[i].bt;
                            p[i].done = 1;
                            completed++;
                            gantt_time[++g] = time;
                        }
                    }
                    break;
                }
            }

            // nothing ready yet, advance time
            if (!ran) time++;
        }
    }

    // print results
    printf("\nProcess\tBurst\tArrival\tQueue\tWaiting\tTurnaround\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].id, p[i].bt, p[i].arrival,
               p[i].queue, p[i].wt, p[i].tt);

    float avgwt = 0, avgtt = 0;
    for (int i = 0; i < n; i++) {
        avgwt += p[i].wt;
        avgtt += p[i].tt;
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