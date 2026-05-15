#include <stdio.h>

typedef struct{
    int pid;
    int at;
    int bt;
    int ct;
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
    } 
    printf("Enter burst time: ");
    for(int i = 0; i < n; i++)
    {
        scanf("%d", &p[i].bt);
    }
    
    // logic

    
    printf("\nPid\tAT\tBT\tCT\tTAT\tWT\n");
    for(int i = 0; i < n; i++) printf("%d\t%d\t%d\t%d\t%d\t%d\n", 
        p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].ct - p[i].at, p[i].ct - p[i].at - p[i].bt);
}