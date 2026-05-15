#include <stdio.h>

#define len 100

typedef struct
{
    int arr[len];
    int front;
    int back;
}Queue;

void initQ(Queue *q);
void enq(Queue *q, int a);
int deq(Queue *q);
int peek(Queue *q);
int isEmpty(Queue *q);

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