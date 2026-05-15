// sjf_with_io.c
// Non-preemptive SJF with one IO per process (CPU1 -> IO -> CPU2)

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
    int io_done;  /* time when IO will complete (valid if phase==1) */
    int ct;       /* completion time (when CPU2 completes) */
    int started;  /* whether CPU1 has started (for RT) */
    int rt;       /* response time (start_time - at) */
} Process;

int main(void) {
    int n;
    if (scanf("%d", &n) != 1 || n <= 0) return 0;

    Process *p = malloc(sizeof(Process) * n);
    if (!p) return 0;

    for (int i = 0; i < n; ++i) {
        p[i].pid = i + 1;
    }

    /* Read inputs: AT CPU1 IO CPU2 for each process */
    for (int i = 0; i < n; ++i) {
        if (scanf("%d %d %d %d", &p[i].at, &p[i].cpu1, &p[i].io, &p[i].cpu2) != 4) {
            free(p);
            return 0;
        }
        p[i].phase = 0;
        p[i].io_done = -1;
        p[i].ct = -1;
        p[i].started = 0;
        p[i].rt = -1;
    }

    /* start time = earliest arrival */
    int time = INT_MAX;
    for (int i = 0; i < n; ++i) if (p[i].at < time) time = p[i].at;
    if (time == INT_MAX) time = 0;

    int finished = 0;

    while (finished < n) {
        /* 1) unblock IO completions that have happened by 'time' */
        for (int i = 0; i < n; ++i) {
            if (p[i].phase == 1 && p[i].io_done <= time) {
                p[i].phase = 2;         /* move to CPU2 */
                /* cpu2 will be available for scheduling immediately */
            }
        }

        /* 2) select shortest next CPU burst among ready processes
             ready = (phase==0 && arrival <= time) OR (phase==2)
           burst = (phase==0) ? cpu1 : cpu2
        */
        int chosen = -1;
        int best_burst = INT_MAX;
        for (int i = 0; i < n; ++i) {
            if (p[i].phase == 0 && p[i].at <= time) {
                if (p[i].cpu1 < best_burst || (p[i].cpu1 == best_burst && p[i].pid < p[chosen].pid)) {
                    chosen = i;
                    best_burst = p[i].cpu1;
                }
            } else if (p[i].phase == 2) {
                if (p[i].cpu2 < best_burst || (p[i].cpu2 == best_burst && (chosen == -1 || p[i].pid < p[chosen].pid))) {
                    chosen = i;
                    best_burst = p[i].cpu2;
                }
            }
        }

        if (chosen == -1) {
            /* nothing ready -> advance time to the nearest event:
               next arrival (phase==0 && at>time) or next IO completion (phase==1 && io_done>time) */
            int next_time = INT_MAX;
            for (int i = 0; i < n; ++i) {
                if (p[i].phase == 0 && p[i].at > time && p[i].at < next_time) next_time = p[i].at;
                if (p[i].phase == 1 && p[i].io_done > time && p[i].io_done < next_time) next_time = p[i].io_done;
            }
            if (next_time == INT_MAX) break; /* nothing left (shouldn't really happen) */
            time = next_time;
            continue;
        }

        /* 3) schedule chosen process: run its current CPU burst to completion (non-preemptive) */
        if (p[chosen].phase == 0) {
            /* starting CPU1 */
            if (!p[chosen].started) {
                p[chosen].started = 1;
                p[chosen].rt = time - p[chosen].at;
            }
            /* run CPU1 fully */
            time += p[chosen].cpu1;
            /* move to IO */
            p[chosen].phase = 1;
            p[chosen].io_done = time + p[chosen].io;
        } else {
            /* phase == 2: run CPU2 fully and finish */
            time += p[chosen].cpu2;
            p[chosen].phase = 3;
            p[chosen].ct = time;
            finished++;
        }
    }

    /* compute TAT and WT, and print table in PID order */
    double sum_tat = 0.0, sum_wt = 0.0;

    printf("\nPID\tAT\tCPU1\tIO\tCPU2\tCT\tTAT\tWT\tRT\n");
    for (int i = 0; i < n; ++i) {
        int id = p[i].pid;
        int at = p[i].at;
        int cpu1 = p[i].cpu1;
        int io = p[i].io;
        int cpu2 = p[i].cpu2;
        int ct = p[i].ct;
        int tat = ct - at;
        int wt = tat - (cpu1 + cpu2);
        int rt = p[i].rt;
        sum_tat += tat;
        sum_wt += wt;
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               id, at, cpu1, io, cpu2, ct, tat, wt, rt);
    }

    printf("\nAverage TAT = %.2f\nAverage WT  = %.2f\n", sum_tat / n, sum_wt / n);

    free(p);
    return 0;
}
