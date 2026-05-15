#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int id;
    int at;
    int bt;
    int rem;
    int ct;
    int prio;
}Process;

static int comp(const void*a, const void*b)
{
    const Process *pa = a;
    const Process *pb = b;

    if(pa->at > pb->at) return 1;
    if(pa->at < pb->at) return -1;
    return pa->id - pb->id;
}

int main(void)
{
    int n;
    printf("number of processes: ");
    scanf("%d", &n);
    Process p[n];
    for(int i = 0; i < n; i++)
    {
        p[i].id = i+1;
    }
    printf("Burst time: \n");
    for(int i = 0; i < n; i++)
    {
        scanf("%d", &p[i].bt);
        p[i].rem = p[i].bt;
    }
    printf("Arrival time: \n");
    for(int i = 0; i < n; i++)
    {
        scanf("%d", &p[i].at);
    }
    printf("Priority: \n");
    for(int i = 0; i < n; i++)
    {
        scanf("%d", &p[i].prio);
    }
    int pre;
    printf("Premeption: ");
    scanf("%d", &pre);

    qsort(p, n, sizeof(Process), comp);
    int time = p[0].at;
    int finish = 0;

    while(finish < n)
    {
        int curr = -1;

        for(int i = 0; i < n; i++)
        {
            if(p[i].rem > 0 && p[i].at <= time)
            {
                if(curr == -1) curr = i;
                else if(p[i].prio < p[curr].prio) curr = i;
                else if(p[i].prio == p[curr].prio && p[i].id < p[curr].id) curr = i;
            }
        }
        
        if(curr == -1) // Nothing has arrived, skip to next arrival
        {
            int next_at = 1000;
            for(int i = 0; i < n; i++)
            {
                if(p[i].at > time && p[i].at < next_at) next_at = p[i].at;
            }
            time = next_at;
            continue;
        }

        if(pre == 0)
        {
            // No preemption, run till completion
            int left = p[curr].rem;
            p[curr].rem = 0;
            time+= left;
            finish++;
            p[curr].ct = time;
            continue;
        }
        else
        {
            // Run till next arrival
            int next_at = 1000;
            for(int i = 0; i < n; i++)
            {
                if(p[i].at > time && p[i].at < next_at) next_at = p[i].at;
            }
            int run = p[curr].rem;
            if(next_at != 1000)
            {
                int left = next_at - time;
                if(left < run)  run = left;
            }

            time += run;
            p[curr].rem -= run;
            if(p[curr].rem == 0)
            {
                p[curr].ct = time;
                finish++;
            }
        }
    }

    int bt[n],at[n], wt[n], tat[n], ct[n], prio[n];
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
        prio[id - 1] = p[i].prio;
        tat_total += ptat;
        wt_total += pwt;
    }

    printf("Avg tat: %.2f\n", tat_total/n);
    printf("Avg wt: %.2f\n", wt_total/n);

    printf("p\t Prio\t AT\t BT\t CT\t TAT\t WT\n");

    for(int i = 0; i < n; i++)
    {
        printf("%d\t %d\t %d\t %d\t %d\t %d\t %d\n", i+1, prio[i], at[i], bt[i], ct[i], tat[i], wt[i]);
    }

}