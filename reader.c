#include <stdio.h>
#include <semaphore.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define len 10
#define num 4

void *reader(void *arg);

void *writer(void *arg);
sem_t wrt, mutex;

int readCnt = 0;

int n = 0;

int main(void)
{
    srand(time(NULL ));
    sem_init(&wrt, 0, 1);
    sem_init(&mutex, 0, 1);
   
    int ids[num];
    for(int i = 0; i < num; i++) ids[i] = i;
    pthread_t p[num];
    for(int i = 0; i < num; i++)
    {
        if(i % 2 == 0) pthread_create(&p[i], NULL, writer, (void *)&ids[i]);
        else pthread_create(&p[i], NULL, reader,(void *) &ids[i]);
    }

    for(int i = 0; i < num; i++)
        pthread_join(p[i], NULL);

    sem_destroy(&wrt);
    sem_destroy(&mutex);
    return 0;
}


void *reader(void *arg)
{
    int id = *(int *) arg;
    for (int i = 0; i < 3; i++)
    {    
        sem_wait(&mutex);
        readCnt++;
        if(readCnt == 1) sem_wait(&wrt);
        sem_post(&mutex);

        printf("Reader % d is reading...\n", id);
        sleep((rand() % 3) + 1);
        sem_wait(&mutex);
        readCnt--;
        if(readCnt == 0) sem_post(&wrt);
        sem_post(&mutex);

    }
}

void *writer(void *arg)
{
    int id = *(int *) arg;
    for (int i = 0; i < 3; i++)
    {    
        sem_wait(&wrt);
        printf("Writer %d is writing...\n", id);
        sleep((rand() % 3) + 1);
        sem_post(&wrt);
    }
}