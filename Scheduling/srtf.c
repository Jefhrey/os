#include <stdio.h>

typedef struct{
    int pid;
    int at;
    int bt;
    int ct;
    int done;
    int rem;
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
        p[i].pid = i;
        p[i].done = 0;
    } 
    printf("Enter burst time: ");
    for(int i = 0; i < n; i++)
    {
        scanf("%d", &p[i].bt);
        p[i].rem = p[i].bt;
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
            completed++;
            p[winner].done = 1;
            p[winner].ct = time;
            winner = -1;
        }   
    }
    
    printf("\nPid\tAT\tBT\tCT\tTAT\tWT\n");
    for(int i = 0; i < n; i++) printf("%d\t%d\t%d\t%d\t%d\t%d\n", 
        p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].ct - p[i].at, p[i].ct - p[i].at - p[i].bt);
}