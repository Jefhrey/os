#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#define NUM 4

int choosing[NUM];
int ticket[NUM];

void *process(void *arg);
int findMax();

int main(void)
{
    pthread_t threads[NUM];
    int ids[NUM];
    memset(choosing, 0, sizeof(choosing));
    memset(ticket, 0, sizeof(ticket));

    for(int i = 0; i < NUM; i++)
    {
        ids[i] = i;
        pthread_create(&threads[i], NULL, process, &ids[i]);
    }

    for(int i = 0; i < NUM; i++)
    {
        pthread_join(threads[i], NULL);
    }
    return 0;
}

void*process(void *arg)
{
    int i = *(int *)arg;
    sleep(rand() % 3);
    choosing[i] = 1;
    ticket[i] = findMax() + 1;
    choosing[i] = 0;
    for(int p = 0; p < NUM; p++)
    {
        while(choosing[p]);
        while(ticket[p] != 0 && 
            ((ticket[i] > ticket[p]) || (ticket[i] == ticket[p] && i > p)));
    }

    printf("Proccess %d is in critical section🔧\n", i);

    ticket[i] = 0;
}


int findMax()
{
    int max = 0;
    for(int i = 0; i < NUM; i++)
    {
        if(ticket[i] > max) max = ticket[i];
    }
    return max;
}