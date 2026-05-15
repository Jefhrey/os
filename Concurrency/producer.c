#include <stdio.h>
#include <semaphore.h>
#include <stdlib.h>
#include <pthread.h>

#define len 10
#define num 4

void *producer(void *arg);

void *consumer(void *arg);
sem_t empty, full, mutex;

int buffer[len];
int pPtr = 0;
int cPtr = 0;

int n = 0;

int main(void)
{
    sem_init(&empty, 0, len);
    sem_init(&full, 0, 0);
    sem_init(&mutex, 0, 1);
   
    for(int i = 0; i < len; i++) buffer[i] = -1;

    pthread_t p[num];
    for(int i = 0; i < num; i++)
    {
        if(i % 2 == 0) pthread_create(&p[i], NULL, producer, NULL);
        else pthread_create(&p[i], NULL, consumer, NULL);
    }

    for(int i = 0; i < num; i++)
        pthread_join(p[i], NULL);

    sem_destroy(&empty);
    sem_destroy(&full);
    sem_destroy(&mutex);
    return 0;
}


void *producer(void *arg)
{

    for (int i = 0; i < 3; i++)
    {    
        sem_wait(&empty);
        sem_wait(&mutex);

        printf("Producer is producing...\n");
        buffer[pPtr] = 1;
        pPtr = (pPtr + 1) % len;
        for(int i = 0; i < len; i++) 
        {
            if(buffer[i] == -1) printf("# ");
            else printf("1 ");
        }
        printf("\n");
        sem_post(&full);
        sem_post(&mutex);
    }
}

void *consumer(void *arg)
{
    for (int i = 0; i < 3; i++)
    {    
        sem_wait(&full);
        sem_wait(&mutex);

        printf("Consumer is consuming...\n");
        buffer[cPtr] = -1;
        cPtr = (cPtr + 1) % len;
        for(int i = 0; i < len; i++) 
        {
            if(buffer[i] == -1) printf("# ");
            else printf("1 ");
        }
        printf("\n");
        sem_post(&empty);
        sem_post(&mutex);
    }
}