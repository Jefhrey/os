#include <stdio.h>

#define len 100
// WORKS WITHOUT QUEUE IMPLEMENTATION
typedef struct
{
    int arr[len];
    int front;
    int back;
}Queue;

typedef struct{
    int pid;
    int at;
    int bt;
    int ct;
    int done;
    int queued;
} Process;

void initQ(Queue *q);
void enq(Queue *q, int a);
int deq(Queue *q);
int peek(Queue *q);
int isEmpty(Queue *q);

Queue q;

int main(void)
{
    initQ(&q);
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
        p[i].queued = 0;
    } 
    printf("Enter burst time: ");
    for(int i = 0; i < n; i++)
    {
        scanf("%d", &p[i].bt);
    }
    
    int time = 0;
    int completed = 0;
    
    while(completed < n)
    {
        // Load processes:
        for(int i = 0; i < n; i++)
        {
            if(p[i].at <= time && !p[i].queued && !p[i].done)
            {
                enq(&q, p[i].pid);
                p[i].queued = 1;
            }
        }

        // Picking target
        int winner = -1;
        for(int i = q.front; i < q.back; i++)
        {
            
            int curr = q.arr[i];
            if(!p[curr].done)
            {
                if(winner == -1) winner = curr;
                else
                {
                    if(p[curr].bt < p[winner].bt) winner = curr;
                    else if(p[curr].bt == p[winner].bt && p[curr].pid < p[winner].pid) winner = curr;
                }
            }
        }

        // If empty, skip to nextArr
        int nextArr = 100;
        if(winner == -1)
        {
            for(int i = 0; i < n; i++)
            {
                if(p[i].at > time && p[i].at < nextArr) nextArr = p[i].at;
            }
            time = nextArr;
            continue;
        }
        
        // Run the process and remove it
        time += p[winner].bt;
        p[winner].ct = time;
        p[winner].done = 1;
        p[winner].queued = 0;
        completed++;    
    }

    printf("\nPid\tAT\tBT\tCT\tTAT\tWT\n");
    for(int i = 0; i < n; i++) printf("%d\t%d\t%d\t%d\t%d\t%d\n", 
        p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].ct - p[i].at, p[i].ct - p[i].at - p[i].bt);
}

void initQ(Queue *q)
{
    q-> front = 0;
    q -> back = 0;
    return; 
}
void enq(Queue *q, int a)
{
    q->arr[q->back++] = a;
    return;
}

int deq(Queue *q)
{
    if(isEmpty(q)) return -1;
    int v = q->arr[q->front];
    q->front++;
    return v;
}

int peek(Queue *q)
{
    if(isEmpty(q)) return -1;
    return q->arr[q->front];
}

int isEmpty(Queue *q)
{
    return q->front == q->back;
}