#include <stdio.h>
#define CAP 100

typedef struct
{
    int pid;
    int at;
    int bt;
    int rem;
    int ct;
    int prio;    // now reflects current queue (1,2,3)
    int queued;
    int done;
    int balance; // init to -1
} Process;

typedef struct
{   
    int data[CAP];
    int front;
    int back;
} Queue;

Queue q1, q2, q3;

int min(int a, int b);
void enq(Queue *q, int a);
int deq(Queue *q);
int peek(Queue *q);
void init_q(Queue *q);
int is_empty(Queue *q);

int main(void)
{
    init_q(&q1);
    init_q(&q2);
    init_q(&q3);

    int n;
    printf("Enter no. of processes: ");
    scanf("%d", &n);

    int completed = 0;
    Process p[n];

    printf("Enter process at: ");
    for(int i = 0; i < n; i++)
    {
        scanf("%d", &p[i].at);
        p[i].pid = i;
        p[i].queued = 0;
        p[i].balance = -1;
        p[i].done = 0;
        p[i].prio = 1; // all start in Q1
    }

    printf("Enter process bt: ");
    for(int i = 0; i < n; i++)
    {
        scanf("%d", &p[i].bt);
        p[i].rem = p[i].bt;
    }

    int time = 0;

    while(completed < n)
    {
        // Load new processes → always Q1
        for(int i = 0; i < n; i++)
        {
            if(p[i].at <= time && !p[i].done && !p[i].queued)
            {
                enq(&q1, i);
                printf("Process %d has been loaded into in q1\n", i);
                p[i].queued = 1;
                p[i].prio = 1;
            }
        }

        // Q1 (RR 3)
        if(!is_empty(&q1))
        {
            int curr = deq(&q1);

            int qt = min(3, p[curr].rem);
            p[curr].rem -= qt;
            time += qt;

            if(p[curr].rem == 0)
            {
                completed++;
                printf("Process %d has been completed in q1\n", curr);
                p[curr].ct = time;
                p[curr].queued = 0;
                p[curr].done = 1;
            }
            else
            {
                p[curr].prio = 2;
                printf("Process %d has been demoted to queue 2\n", curr);
                enq(&q2, curr);
            }
        }

        // Q2 (RR 5 with preemption)
        else if(!is_empty(&q2))
        {
            int curr = peek(&q2);

            if(p[curr].balance == -1)
                p[curr].balance = 5;

            int qt = min(p[curr].rem, p[curr].balance);

            int nextArr = time + qt;

            for(int i = 0; i < n; i++)
            {
                if(p[i].at > time && p[i].at < nextArr)
                {
                    nextArr = p[i].at; // arrival → Q1 preempts
                }
            }

            qt = nextArr - time;

            p[curr].rem -= qt;
            p[curr].balance -= qt;
            time += qt;

            if(p[curr].rem == 0)
            {
                deq(&q2);
                completed++;
                printf("Process %d has been completed in q2\n", curr);
                p[curr].done = 1;
                p[curr].ct = time;
                p[curr].queued = 0;
            }
            else if(p[curr].balance == 0)
            {
                deq(&q2);
                p[curr].balance = -1;
                p[curr].prio = 3;
                printf("Process %d has been demoted to queue 3\n", curr);
                enq(&q3, curr);
            }
        }

        // Q3 (FCFS with preemption)
        else if(!is_empty(&q3))
        {
            int curr = peek(&q3);

            int nextArr = time + p[curr].rem;

            for(int i = 0; i < n; i++)
            {
                if(p[i].at > time && p[i].at < nextArr)
                {
                    nextArr = p[i].at; // new arrival → Q1
                }
            }

            int qt = nextArr - time;

            p[curr].rem -= qt;
            time += qt;

            if(p[curr].rem == 0)
            {
                deq(&q3);
                completed++;
                printf("Process %d has been completed in q3\n", curr);
                p[curr].done = 1;
                p[curr].ct = time;
                p[curr].queued = 0;
            }
        }

        // CPU idle
        else
        {
            int nextTime = 1000000;
            for(int i = 0; i < n; i++)
            {
                if(p[i].at > time && p[i].at < nextTime)
                {
                    nextTime = p[i].at;
                }
            }
            time = nextTime;
        }
    }

    // Output
    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");
    for(int i = 0; i < n; i++)
    {
        int tat = p[i].ct - p[i].at;
        int wt = tat - p[i].bt;
        printf("%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid, p[i].at, p[i].bt,
               p[i].ct, tat, wt);
    }

    return 0;
}

int min(int a, int b)
{
    return (a < b) ? a : b;
}

void init_q(Queue *q)
{
    q->front = 0;
    q->back = 0;
}

int is_empty(Queue *q)
{
    return q->front == q->back;
}

void enq(Queue *q, int a)
{
    q->data[q->back++] = a;
}

int deq(Queue *q)
{
    return q->data[q->front++];
}

int peek(Queue *q)
{
    if(is_empty(q)) return -1;
    return q->data[q->front];
}