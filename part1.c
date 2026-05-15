#include <stdio.h>
#include <string.h>

void fcfs() {
    printf("\n========== PART 1: FCFS SCHEDULING ==========\n");

    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int pid[n], burst[n], waiting[n], turnaround[n];

    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;
        printf("Enter burst time for P%d: ", pid[i]);
        scanf("%d", &burst[i]);
    }

    /* Calculate waiting and turnaround times */
    waiting[0] = 0;
    turnaround[0] = burst[0];
    for (int i = 1; i < n; i++) {
        waiting[i] = waiting[i-1] + burst[i-1];
        turnaround[i] = waiting[i] + burst[i];
    }

    /* Print results */
    printf("\nProcess\tBurst\tWaiting\tTurnaround\n");
    float avg_wt = 0, avg_tat = 0;
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\n", pid[i], burst[i], waiting[i], turnaround[i]);
        avg_wt  += waiting[i];
        avg_tat += turnaround[i];
    }
    printf("Average Waiting Time    : %.2f\n", avg_wt / n);
    printf("Average Turnaround Time : %.2f\n", avg_tat / n);

#include <stdio.h>
#include <string.h>

void fcfs() {
    printf("\n========== PART 1: FCFS SCHEDULING ==========\n");

    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int pid[n], burst[n], waiting[n], turnaround[n];

    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;
        printf("Enter burst time for P%d: ", pid[i]);
        scanf("%d", &burst[i]);
    }

    /* Calculate waiting and turnaround times */
    waiting[0] = 0;
    turnaround[0] = burst[0];
    for (int i = 1; i < n; i++) {
        waiting[i] = waiting[i-1] + burst[i-1];
        turnaround[i] = waiting[i] + burst[i];
    }

    /* Print results */
    printf("\nProcess\tBurst\tWaiting\tTurnaround\n");
    float avg_wt = 0, avg_tat = 0;
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\n", pid[i], burst[i], waiting[i], turnaround[i]);
        avg_wt  += waiting[i];
        avg_tat += turnaround[i];
    }
    printf("Average Waiting Time    : %.2f\n", avg_wt / n);
    printf("Average Turnaround Time : %.2f\n", avg_tat / n);

    /* Gantt Chart */
    printf("\nGantt Chart:\n|");
    for (int i = 0; i < n; i++) printf(" P%d |", pid[i]);
    printf("\n0");
    int time = 0;
    for (int i = 0; i < n; i++) {
        time += burst[i];
        printf("   %d", time);
    }
    printf("\n");
}

/* ============================================================
 * PART 2: SJF (Non-Preemptive)
 * ============================================================ */
void sjf() {
    printf("\n========== PART 2: SJF SCHEDULING ==========\n");

    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int pid[n], burst[n], waiting[n], turnaround[n];

    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;
        printf("Enter burst time for P%d: ", pid[i]);
        scanf("%d", &burst[i]);
    }

    /* Sort by burst time (bubble sort), keep pid aligned */
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (burst[j] > burst[j+1]) {
                int tmp = burst[j]; burst[j] = burst[j+1]; burst[j+1] = tmp;
                tmp = pid[j];   pid[j]   = pid[j+1];   pid[j+1]   = tmp;
            }
        }
    }

    /* Calculate times */
    waiting[0] = 0;
    turnaround[0] = burst[0];
    for (int i = 1; i < n; i++) {
        waiting[i] = waiting[i-1] + burst[i-1];
        turnaround[i] = waiting[i] + burst[i];
    }

    printf("\nProcess\tBurst\tWaiting\tTurnaround\n");
    float avg_wt = 0, avg_tat = 0;
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\n", pid[i], burst[i], waiting[i], turnaround[i]);
        avg_wt  += waiting[i];
        avg_tat += turnaround[i];
    }
    printf("Average Waiting Time    : %.2f\n", avg_wt / n);
    printf("Average Turnaround Time : %.2f\n", avg_tat / n);

    printf("\nGantt Chart:\n|");
    for (int i = 0; i < n; i++) printf(" P%d |", pid[i]);
    printf("\n0");
    int time = 0;
    for (int i = 0; i < n; i++) {
        time += burst[i];
        printf("   %d", time);
    }
    printf("\n");
}

/* ============================================================
 * PART 3: Priority (Non-Preemptive, lower number = higher priority)
 * ============================================================ */
void priority_scheduling() {
    printf("\n========== PART 3: PRIORITY SCHEDULING ==========\n");

    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int pid[n], burst[n], priority[n], waiting[n], turnaround[n];

    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;
        printf("Enter burst time and priority for P%d: ", pid[i]);
        scanf("%d %d", &burst[i], &priority[i]);
    }

    /* Sort by priority ascending (lower value = higher priority) */
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (priority[j] > priority[j+1]) {
                int tmp;
                tmp = priority[j]; priority[j] = priority[j+1]; priority[j+1] = tmp;
                tmp = burst[j];    burst[j]    = burst[j+1];    burst[j+1]    = tmp;
                tmp = pid[j];      pid[j]      = pid[j+1];      pid[j+1]      = tmp;
            }
        }
    }

    waiting[0] = 0;
    turnaround[0] = burst[0];
    for (int i = 1; i < n; i++) {
        waiting[i] = waiting[i-1] + burst[i-1];
        turnaround[i] = waiting[i] + burst[i];
    }

    printf("\nProcess\tBurst\tPriority\tWaiting\tTurnaround\n");
    float avg_wt = 0, avg_tat = 0;
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t\t%d\t%d\n", pid[i], burst[i], priority[i], waiting[i], turnaround[i]);
        avg_wt  += waiting[i];
        avg_tat += turnaround[i];
    }
    printf("Average Waiting Time    : %.2f\n", avg_wt / n);
    printf("Average Turnaround Time : %.2f\n", avg_tat / n);

    printf("\nGantt Chart:\n|");
    for (int i = 0; i < n; i++) printf(" P%d |", pid[i]);
    printf("\n0");
    int time = 0;
    for (int i = 0; i < n; i++) {
        time += burst[i];
        printf("   %d", time);
    }
    printf("\n");
}

/* ============================================================
 * PART 4: Round Robin (Preemptive)
 * ============================================================ */
void round_robin() {
    printf("\n========== PART 4: ROUND ROBIN SCHEDULING ==========\n");

    int n, quantum;
    printf("Enter number of processes: ");
    scanf("%d", &n);
    printf("Enter time quantum: ");
    scanf("%d", &quantum);

    int pid[n], burst[n], remaining[n];
    int waiting[n], turnaround[n];
    memset(waiting, 0, sizeof(waiting));

    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;
        printf("Enter burst time for P%d: ", pid[i]);
        scanf("%d", &burst[i]);
        remaining[i] = burst[i];
    }

    /* Gantt chart storage */
    int gantt_pid[500], gantt_time[501];
    int gantt_len = 0;
    int time = 0, done = 0;

    while (done < n) {
        done = 0;
        for (int i = 0; i < n; i++) {
            if (remaining[i] > 0) {
                int run = (remaining[i] < quantum) ? remaining[i] : quantum;
                gantt_pid[gantt_len] = pid[i];
                gantt_time[gantt_len] = time;
                gantt_len++;
                time += run;
                remaining[i] -= run;
                if (remaining[i] == 0) {
                    turnaround[i] = time;
                    waiting[i] = turnaround[i] - burst[i];
                }
            }
            if (remaining[i] == 0) done++;
        }
    }
    gantt_time[gantt_len] = time;

    printf("\nProcess\tBurst\tWaiting\tTurnaround\n");
    float avg_wt = 0, avg_tat = 0;
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\n", pid[i], burst[i], waiting[i], turnaround[i]);
        avg_wt  += waiting[i];
        avg_tat += turnaround[i];
    }
    printf("Average Waiting Time    : %.2f\n", avg_wt / n);
    printf("Average Turnaround Time : %.2f\n", avg_tat / n);

    printf("\nGantt Chart:\n|");
    for (int i = 0; i < gantt_len; i++) printf(" P%d |", gantt_pid[i]);
    printf("\n%d", gantt_time[0]);
    for (int i = 0; i < gantt_len; i++) printf("   %d", gantt_time[i+1]);
    printf("\n");
}

/* ============================================================
 * PART 5: Multilevel Queue Fixed Priority Scheduling
 *   Queue 1 (System processes) -> RR with q=2
 *   Queue 2 (User  processes)  -> FCFS
 * ============================================================ */
void multilevel_queue() {
    printf("\n========== PART 5: MULTILEVEL QUEUE SCHEDULING ==========\n");

    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int pid[n], burst[n], arrival[n], queue[n];
    int remaining[n];
    int waiting[n], turnaround[n], finish[n];
    memset(waiting, 0, sizeof(int)*n);

    printf("Enter quantum for RR (Queue 1): ");
    int quantum;
    scanf("%d", &quantum);

    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;
        printf("Enter burst time, arrival time, queue number for P%d: ", pid[i]);
        scanf("%d %d %d", &burst[i], &arrival[i], &queue[i]);
        remaining[i] = burst[i];
    }

    /* Gantt chart */
    int gantt_pid[500], gantt_time[501];
    int gantt_len = 0;
    int time = 0;

    /* --- Phase 1: Run all Queue 1 processes with RR --- */
    /* We process Queue 1 processes in order of arrival, using RR */
    int q1_done_count = 0;
    int q1_total = 0;
    for (int i = 0; i < n; i++) if (queue[i] == 1) q1_total++;

    while (q1_done_count < q1_total) {
        int made_progress = 0;
        for (int i = 0; i < n; i++) {
            if (queue[i] == 1 && remaining[i] > 0 && arrival[i] <= time) {
                int run = (remaining[i] < quantum) ? remaining[i] : quantum;
                gantt_pid[gantt_len] = pid[i];
                gantt_time[gantt_len] = time;
                gantt_len++;
                time += run;
                remaining[i] -= run;
                made_progress = 1;
                if (remaining[i] == 0) {
                    finish[i] = time;
                    q1_done_count++;
                }
            }
        }
        /* If no progress, advance time */
        if (!made_progress) time++;
    }

    /* --- Phase 2: Run Queue 2 processes with FCFS --- */
    /* Sort queue 2 by arrival time */
    int order[n], q2_count = 0;
    for (int i = 0; i < n; i++) if (queue[i] == 2) order[q2_count++] = i;
    /* Bubble sort by arrival */
    for (int i = 0; i < q2_count-1; i++)
        for (int j = 0; j < q2_count-i-1; j++)
            if (arrival[order[j]] > arrival[order[j+1]]) {
                int tmp = order[j]; order[j] = order[j+1]; order[j+1] = tmp;
            }

    for (int k = 0; k < q2_count; k++) {
        int i = order[k];
        if (time < arrival[i]) time = arrival[i];
        gantt_pid[gantt_len] = pid[i];
        gantt_time[gantt_len] = time;
        gantt_len++;
        time += burst[i];
        finish[i] = time;
    }
    gantt_time[gantt_len] = time;

    /* Calculate waiting and turnaround */
    for (int i = 0; i < n; i++) {
        turnaround[i] = finish[i] - arrival[i];
        waiting[i] = turnaround[i] - burst[i];
    }

    printf("\nProcess\tBurst\tArrival\tQueue\tWaiting\tTurnaround\n");
    float avg_wt = 0, avg_tat = 0;
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               pid[i], burst[i], arrival[i], queue[i], waiting[i], turnaround[i]);
        avg_wt  += waiting[i];
        avg_tat += turnaround[i];
    }
    printf("Average Waiting Time    : %.2f\n", avg_wt / n);
    printf("Average Turnaround Time : %.2f\n", avg_tat / n);

    printf("\nGantt Chart:\n|");
    for (int i = 0; i < gantt_len; i++) printf(" P%d |", gantt_pid[i]);
    printf("\n%d", gantt_time[0]);
    for (int i = 0; i < gantt_len; i++) printf("  %d", gantt_time[i+1]);
    printf("\n");
}

/* ============================================================
 * MAIN MENU
 * ============================================================ */
int main() {
    int choice;
    do {
        printf("\n====== CPU SCHEDULING ALGORITHMS MENU ======\n");
        printf("1. FCFS (Non-Preemptive)\n");
        printf("2. SJF  (Non-Preemptive)\n");
        printf("3. Priority (Non-Preemptive)\n");
        printf("4. Round Robin (Preemptive)\n");
        printf("5. Multilevel Queue Fixed Priority\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: fcfs();                  break;
            case 2: sjf();                   break;
            case 3: priority_scheduling();   break;
            case 4: round_robin();           break;
            case 5: multilevel_queue();      break;
            case 0: printf("Exiting...\n");  break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);

    return 0;
}
