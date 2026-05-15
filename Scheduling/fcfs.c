#include <stdio.h>
#include <stdlib.h>

typedef struct{
    int pid;
    int at;
    int bt;
    int ct;
} Process;

static int comp(const void* a, const void *b);

static int comp1(const void* a, const void *b);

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

    qsort(p, n, sizeof(Process), comp);

    int completed = 0;
    int time = p[0].at;
	
	for(int i = 0; i < n; i++)
	{
        if(p[i]. at > time) time = p[i].at;
		time += p[i].bt;
		p[i].ct = time;
	}
	qsort(p, n, sizeof(Process), comp1);
    printf("\nPid\tAT\tBT\tCT\tTAT\tWT\n");
    for(int i = 0; i < n; i++) printf("%d\t%d\t%d\t%d\t%d\t%d\n", 
        p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].ct - p[i].at, p[i].ct - p[i].at - p[i].bt);
}

static int comp(const void* a, const void *b)
{
  const Process *pa = a;
  const Process *pb = b;
  if(pa->at < pb->at) return -1;
  if(pa-> at > pb->at) return 1;
  else return 0;
}

static int comp1(const void* a, const void *b)
{
  const Process *pa = a;
  const Process *pb = b;
  if(pa->pid < pb->pid) return -1;
  if(pa->pid > pb->pid) return 1;
  else return 0;
}