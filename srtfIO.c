#include <stdio.h>

typedef struct{
    int pid;
    int at;
    int bt1;
    int bt2;
    int io;
    int ct;
    int done;
    int bal;
    int rem;

    int mode; // 0. b1    1. io   2. b2  
} Process;


int main(void)
{
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);
    Process p[n];
    printf("Enter arrival time: ");
    for(int i = 0; i < n; i++)
    {
        scanf("%d", &p[i].at);
        p[i].bal = p[i].at;
        p[i].pid = i;
        p[i].done = 0;
        p[i].mode = 0;
    } 
    printf("Enter burst time1: ");
    for(int i = 0; i < n; i++)
    {
        scanf("%d", &p[i].bt1);
        p[i].rem = p[i].bt1;
    }

    printf("Enter burst time2: ");
    for(int i = 0; i < n; i++)
    {
        scanf("%d", &p[i].bt2);
    }

    printf("Enter IO time: ");
    for(int i = 0; i < n; i++)
    {
        scanf("%d", &p[i].io);
    }
    
    // logic
    int time = 0;
    int completed = 0;
    int winner = -1;
    while(completed < n)
    {
        for(int i = 0; i < n; i++)
        {
            if(p[i].at <= time && !p[i].done)
            {
                if(winner == -1) winner = i;
                else if(p[i].rem < p[winner].rem) winner = i;
            }
        }
        

        if(winner == -1)
        {
            int nextArr = 100;
            for(int i = 0; i < n; i++)
            {
                if(p[i].at > time && p[i].at < nextArr && !p[i].done) nextArr = p[i].at;
            }
            time = nextArr;
            continue;
        }

        // Run till next process arrives
        int nextArr = p[winner].rem + time;
        for(int i = 0; i < n; i++)
        {
            if(p[i].at > time && p[i].at < nextArr && !p[i].done) nextArr = p[i].at;
        }

        int runTime = nextArr - time;
        p[winner].rem -= runTime;
        time += runTime;
        if(p[winner].rem == 0)
        {
            // Determine if Process is in b1 or b2
            if(p[winner].mode == 0)
            {
                p[winner].mode = 1;
                p[winner].at = time + p[winner].io;
                p[winner].rem = p[winner].bt2;
                winner = -1;
            }

            else if(p[winner].mode == 1)
            {
                p[winner].mode = 2;
                p[winner].done = 1;
                p[winner].ct = time;
                completed++;
                winner = -1;
            }
        }   
    }
    
    printf("\nPid\tAT\tBT1\tIO\tBT2\tCT\tTAT\tWT\n");
    for(int i = 0; i < n; i++) printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n", 
        p[i].pid, p[i].bal, p[i].bt1, p[i].io, p[i].bt2, p[i].ct, p[i].ct - p[i].bal, p[i].ct - p[i].bal - p[i].bt1 - p[i].bt2);
}