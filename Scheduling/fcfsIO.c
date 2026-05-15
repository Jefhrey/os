// fcfs_with_io.c
// FCFS scheduler with one IO per process: CPU1 -> IO -> CPU2 (non-preemptive)

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct {
    int pid;
    int at;
    int cpu1;
    int io;
    int cpu2;

    int phase;    /* 0 = CPU1, 1 = IO, 2 = CPU2, 3 = DONE */
    int io_done;  /* when IO will finish (valid if phase==1) */
    int ct;       /* completion time (when CPU2 finishes) */
} Proc;

int main(void) {
    int n;
    if (scanf("%d", &n) != 1 || n <= 0) return 0;

    Proc *p = malloc(sizeof(Proc) * n);
    if (!p) return 0;

    /* read PIDs (allow user to supply custom IDs or use 1..n) */
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &p[i].pid) != 1) { free(p); return 0; }
        p[i].phase = 0;
        p[i].io_done = -1;
        p[i].ct = -1;
    }

    /* arrival times */
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &p[i].at) != 1) { free(p); return 0; }
    }

    /* read CPU1 IO CPU2 for each process */
    for (int i = 0; i < n; ++i) {
        if (scanf("%d %d %d", &p[i].cpu1, &p[i].io, &p[i].cpu2) != 3) { free(p); return 0; }
    }

    /* ready queue (circular) stores indices into p[] */
    int qcap = n + 16;
    int *q = malloc(sizeof(int) * qcap);
    int qhead = 0, qtail = 0; // [qhead..qtail) modulo qcap

    auto_enqueue: ; /* label not used; chosen to keep code flow similar to explanation */

    /* helper lambdas as functions (in plain C) */
    #define Q_EMPTY ((qhead) == (qtail))
    #define Q_ENQUEUE(idx) do { q[qtail] = (idx); qtail = (qtail + 1) % qcap; } while(0)
    #define Q_DEQUEUE() ({ int _v = -1; if (!Q_EMPTY) { _v = q[qhead]; qhead = (qhead + 1) % qcap; } _v; })

    /* bookkeeping arrays */
    char *in_queue = calloc(n, 1);   /* true if index is currently in ready queue */
    char *done = calloc(n, 1);       /* true if process finished */

    /* start time = earliest arrival */
    int time = INT_MAX;
    for (int i = 0; i < n; ++i) if (p[i].at < time) time = p[i].at;
    if (time == INT_MAX) time = 0;

    int completed = 0;

    while (completed < n) {
        /* 1) enqueue newly arrived processes (in index order, preserving user order for ties) */
        for (int i = 0; i < n; ++i) {
            if (!in_queue[i] && !done[i] && p[i].phase == 0 && p[i].at <= time) {
                Q_ENQUEUE(i);
                in_queue[i] = 1;
            }
        }

        /* 1b) enqueue processes whose IO completed by now */
        for (int i = 0; i < n; ++i) {
            if (!in_queue[i] && !done[i] && p[i].phase == 1 && p[i].io_done <= time) {
                p[i].phase = 2; /* ready for CPU2 */
                Q_ENQUEUE(i);
                in_queue[i] = 1;
            }
        }

        /* 2) if queue empty, jump to next event (next arrival or next IO completion) */
        if (Q_EMPTY) {
            int next_time = INT_MAX;
            for (int i = 0; i < n; ++i) {
                if (!done[i]) {
                    if (p[i].phase == 0 && p[i].at > time && p[i].at < next_time) next_time = p[i].at;
                    if (p[i].phase == 1 && p[i].io_done > time && p[i].io_done < next_time) next_time = p[i].io_done;
                }
            }
            if (next_time == INT_MAX) break; /* nothing left */
            time = next_time;
            continue;
        }

        /* 3) dequeue next process (FCFS order) */
        int idx = Q_DEQUEUE();
        in_queue[idx] = 0;

        /* 4) run its current CPU burst to completion (non-preemptive) */
        if (p[idx].phase == 0) {
            /* CPU1 */
            time += p[idx].cpu1;
            /* go to IO */
            p[idx].phase = 1;
            p[idx].io_done = time + p[idx].io;
        } else if (p[idx].phase == 2) {
            /* CPU2 -> finish process */
            time += p[idx].cpu2;
            p[idx].phase = 3;
            p[idx].ct = time;
            done[idx] = 1;
            completed++;
        } else {
            /* shouldn't happen: only phases 0 or 2 should be enqueued */
        }

        /* loop continues: arrivals and IO completions that happened during this CPU run
           will be enqueued at the top of the loop (next iteration) */
    }

    /* compute and print results: PID order as given in input */
    double sum_tat = 0.0, sum_wt = 0.0;
    printf("\nPID\tAT\tCPU1\tIO\tCPU2\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; ++i) {
        int at = p[i].at;
        int c1 = p[i].cpu1;
        int io = p[i].io;
        int c2 = p[i].cpu2;
        int ct = p[i].ct;
        int tat = ct - at;
        int wt = tat - (c1 + c2);
        sum_tat += tat;
        sum_wt += wt;
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, at, c1, io, c2, ct, tat, wt);
    }

    printf("\nAverage TAT = %.2f\nAverage WT  = %.2f\n", sum_tat / n, sum_wt / n);

    free(p);
    free(q);
    free(in_queue);
    free(done);
    return 0;
}
