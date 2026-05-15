#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int id;
    int at;
    int bt;
    int rem;
    int ct;
} Process;

int q[100];
int size = 0;

int dequeue()
{
    if(size == 0) return -1;
    int v = q[0];
    for(int i = 1; i < size; i++) q[i-1] = q[i];
    size--;
    return v;
}

void enqueue(int a)
{
    q[size++] = a;
}

static int comp(const void *a, const void *b)
{
    const Process *pa = a;
    const Process *pb = b;
    if(pa->at < pb->at) return -1;
    if(pa-> at > pb->at) return 1;
    return pa->id - pb->id;
}


int main(void)
{
    int n;
    printf("Number of processes: ");
    scanf("%d", &n);
    printf("Burst time: \n");
    Process p[100];
    for(int i = 0; i < n; i++) 
    {
        scanf("%d", &p[i].bt);
        p[i].id = i+1;
        p[i].rem = p[i].bt; 
    }
    printf("Arrival time: \n");
    for(int i = 0; i < n; i++) scanf("%d", &p[i].at);
    int tq;
    printf("Time quantum: ");
    scanf("%d", &tq);

    // Sort process array
    qsort(p, n, sizeof(Process), comp);

    int time = p[0].at;
    int finish = 0;
    int arrived = 0;


    while(finish < n)
    {
        // Enqueue arrived processes
        while(arrived < n && p[arrived].at <= time)
        {
            enqueue(arrived);
            arrived++;
        }

        // If empty, skip to next arrival
        if(size == 0)
        {
            if(arrived < n)
            {
                time = p[arrived].at;
                continue;
            }
            else break;
        }

        // Select the process and execute it
        int curr = dequeue();
        if(curr == -1) continue;

        int run;
        if(p[curr].rem <= tq)   run = p[curr].rem;
        else    run = tq;

        p[curr].rem -= run;
        time += run;
        // Add processes that arrived in the meanwhile
        while(arrived < n && p[arrived].at <= time)
        {
            enqueue(arrived);
            arrived++;
        }

        if(p[curr].rem > 0) enqueue(curr);
        else
        {
            finish++;
            p[curr].ct = time;
        }

        // If next process is diff, add context switch
        int next;
        if(size > 0) next = q[0];
        else continue;
        if(next != curr)    time++;
    }

    int bt[n],at[n], wt[n], tat[n], ct[n];
    float tat_total = 0;
    float wt_total = 0;
    for(int i = 0; i < n; i++)
    {
        int id = p[i].id;
        int pct = p[i].ct;
        int pbt = p[i].bt;
        int pat = p[i].at;
        int ptat = pct - pat;
        int pwt = ptat - pbt;

        ct[id - 1] = pct;
        at[id - 1] = pat;
        bt[id - 1] = pbt;
        tat[id - 1] = ptat;
        wt[id - 1] = pwt;

        tat_total += ptat;
        wt_total += pwt;
    }

    printf("Avg tat: %.2f\n", tat_total/n);
    printf("Avg wt: %.2f\n", wt_total/n);

    printf("p\t AT\t BT\t CT\t TAT\t WT\n");

    for(int i = 0; i < n; i++)
    {
        printf("%d\t %d\t %d\t %d\t %d\t %d\n", i+1, at[i], bt[i], ct[i], tat[i], wt[i]);
    }
    return 0;
}

