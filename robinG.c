#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXP 200
#define QCAP 1000
#define EV_INIT 128

typedef struct {
    int pid;
    int at;
    int bt;
    int rem;
    int comp;
} Proc;

typedef struct {
    int pid; // 0 = IDLE
    int start;
    int end;
} Event;

/* queue helpers (circular) */
static void enqueue(int q[], int *head, int *tail, int cap, int val) {
    int next = (*tail + 1) % cap;
    if (next == *head) {
        fprintf(stderr, "ready queue overflow\n");
        exit(1);
    }
    q[*tail] = val;
    *tail = next;
}

static int dequeue(int q[], int *head, int *tail, int cap) {
    if (*head == *tail) return -1;
    int val = q[*head];
    *head = (*head + 1) % cap;
    return val;
}

/* add event with coalescing */
static void add_event(Event **evs, int *nev, int *ecap, int pid, int s, int e) {
    if (s >= e) return;
    if (*nev > 0 && (*evs)[*nev - 1].pid == pid && (*evs)[*nev - 1].end == s) {
        (*evs)[*nev - 1].end = e;
        return;
    }
    if (*nev >= *ecap) {
        *ecap *= 2;
        *evs = realloc(*evs, (*ecap) * sizeof(Event));
        if (!*evs) { perror("realloc"); exit(1); }
    }
    (*evs)[*nev].pid = pid;
    (*evs)[*nev].start = s;
    (*evs)[*nev].end = e;
    (*nev)++;
}

static int cmp_arrival(const void *a, const void *b) {
    const Proc *pa = a;
    const Proc *pb = b;
    if (pa->at != pb->at) return pa->at - pb->at;
    return pa->pid - pb->pid;
}

int main(void) {
    int n;
    Proc p[MAXP];

    printf("Enter number of processes (max %d): ", MAXP);
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAXP) {
        fprintf(stderr, "Invalid number of processes\n");
        return 1;
    }

    for (int i = 0; i < n; ++i) {
        p[i].pid = i + 1;
        printf("P%d Arrival Time: ", p[i].pid);
        if (scanf("%d", &p[i].at) != 1) { fprintf(stderr, "bad input\n"); return 1; }
        printf("P%d Burst  Time: ", p[i].pid);
        if (scanf("%d", &p[i].bt) != 1) { fprintf(stderr, "bad input\n"); return 1; }
        if (p[i].at < 0 || p[i].bt <= 0) { fprintf(stderr, "AT must be >=0 and BT > 0\n"); return 1; }
        p[i].rem = p[i].bt;
        p[i].comp = -1;
    }

    int quantum;
    printf("Enter time quantum: ");
    if (scanf("%d", &quantum) != 1 || quantum <= 0) { fprintf(stderr, "Invalid quantum\n"); return 1; }

    /* sort by arrival time */
    qsort(p, n, sizeof(Proc), cmp_arrival);

    /* ready queue stores indices into p[] */
    int q[QCAP];
    int qhead = 0, qtail = 0;

    /* events dynamic array */
    Event *events = malloc(EV_INIT * sizeof(Event));
    if (!events) { perror("malloc"); return 1; }
    int nev = 0, ecap = EV_INIT;

    int time = 0;
    int arrived_idx = 0;
    int finished = 0;

    /* start time: if first arrival > 0, CPU is idle until then */
    if (arrived_idx < n) time = p[0].at;

    while (finished < n) {
        /* enqueue all arrivals up to current time */
        while (arrived_idx < n && p[arrived_idx].at <= time) {
            enqueue(q, &qhead, &qtail, QCAP, arrived_idx);
            arrived_idx++;
        }

        if (qhead == qtail) {
            /* ready empty -> idle until next arrival */
            if (arrived_idx < n) {
                int next_at = p[arrived_idx].at;
                add_event(&events, &nev, &ecap, 0, time, next_at); // IDLE
                time = next_at;
                continue;
            } else {
                break; /* all done */
            }
        }

        int idx = dequeue(q, &qhead, &qtail, QCAP);
        if (idx < 0) continue;

        int run = (p[idx].rem <= quantum) ? p[idx].rem : quantum;
        int start = time;
        int end = time + run;
        add_event(&events, &nev, &ecap, p[idx].pid, start, end);

        /* advance time and update remaining */
        time = end;
        p[idx].rem -= run;

        /* enqueue any processes that arrived during this slice */
        while (arrived_idx < n && p[arrived_idx].at <= time) {
            enqueue(q, &qhead, &qtail, QCAP, arrived_idx);
            arrived_idx++;
        }

        if (p[idx].rem > 0) {
            enqueue(q, &qhead, &qtail, QCAP, idx);
        } else {
            p[idx].comp = time;
            finished++;
        }
    }

    /* compute WT and TAT and prepare results by PID order */
    long total_wt = 0, total_tat = 0;
    int *wt = malloc(n * sizeof(int));
    int *tat = malloc(n * sizeof(int));
    int *compl = malloc(n * sizeof(int));
    int *arrt = malloc(n * sizeof(int));
    int *burst = malloc(n * sizeof(int));
    if (!wt || !tat || !compl || !arrt || !burst) { perror("malloc"); return 1; }

    for (int i = 0; i < n; ++i) {
        int pid = p[i].pid;
        int comp = p[i].comp;
        int at = p[i].at;
        int bt = p[i].bt;
        int t = comp - at;
        int w = t - bt;
        /* store at index pid-1 to print in PID order */
        wt[pid - 1] = w;
        tat[pid - 1] = t;
        compl[pid - 1] = comp;
        arrt[pid - 1] = at;
        burst[pid - 1] = bt;
        total_wt += w;
        total_tat += t;
    }

    /* print table in PID order */
    printf("\n+-----+----+----+----+-----+\n");
    printf("| PID | AT | BT | WT | TAT |\n");
    printf("+-----+----+----+----+-----+\n");
    for (int i = 0; i < n; ++i) {
        printf("| %3d | %2d | %2d | %2d | %3d |\n", i + 1, arrt[i], burst[i], wt[i], tat[i]);
    }
    printf("+-----+----+----+----+-----+\n");
    printf("Total Waiting Time      : %ld\n", total_wt);
    printf("Average Waiting Time    : %.2f\n", (double)total_wt / n);
    printf("Total Turnaround Time   : %ld\n", total_tat);
    printf("Average Turnaround Time : %.2f\n\n", (double)total_tat / n);

    /* print ASCII Gantt chart */
    printf("GANTT CHART\n");
    /* top bar */
    printf(" ");
    for (int e = 0; e < nev; ++e) {
        int dur = events[e].end - events[e].start;
        for (int k = 0; k < dur; ++k) printf("--");
        printf(" ");
    }
    printf("\n|");

    /* label line */
    for (int e = 0; e < nev; ++e) {
        int dur = events[e].end - events[e].start;
        int width = dur * 2; /* characters inside the block */
        char label[32];
        if (events[e].pid == 0) snprintf(label, sizeof(label), "IDLE");
        else snprintf(label, sizeof(label), "P%d", events[e].pid);
        int lablen = (int)strlen(label);
        if (lablen > width) lablen = width; /* truncate */
        int left = (width - lablen) / 2;
        int right = width - lablen - left;
        for (int i = 0; i < left; ++i) printf(" ");
        /* print only lablen chars of label */
        for (int i = 0; i < lablen; ++i) putchar(label[i]);
        for (int i = 0; i < right; ++i) printf(" ");
        printf("|");
    }
    printf("\n ");

    /* bottom bar */
    for (int e = 0; e < nev; ++e) {
        int dur = events[e].end - events[e].start;
        for (int k = 0; k < dur; ++k) printf("--");
        printf(" ");
    }
    printf("\n");

    /* times line: print start time of first event, then spaces then each end time */
    if (nev > 0) {
        printf("%d", events[0].start);
        for (int e = 0; e < nev; ++e) {
            int dur = events[e].end - events[e].start;
            for (int s = 0; s < dur * 2 + 1; ++s) printf(" ");
            printf("%d", events[e].end);
        }
        printf("\n");
    }

    free(events);
    free(wt); free(tat); free(compl); free(arrt); free(burst);
    return 0;
}
