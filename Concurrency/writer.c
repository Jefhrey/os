#include <stdio.h>
#include <semaphore.h>
#include <stdlib.h>
#include <pthread.h>

#define num 4

void *reader(void *arg);
void *writer(void *arg);

sem_t wrt, mutex, readTry, mutex2;
int readCnt = 0;
int writeCnt = 0;

int main(void)
{
    sem_init(&wrt,     0, 1);
    sem_init(&mutex,   0, 1);
    sem_init(&readTry, 0, 1);
    sem_init(&mutex2,  0, 1);

    int ids[num];
    for(int i = 0; i < num; i++) ids[i] = i;

    pthread_t p[num];
    for(int i = 0; i < num; i++)
    {
        if(i % 2 == 0) pthread_create(&p[i], NULL, writer, (void *)&ids[i]);
        else            pthread_create(&p[i], NULL, reader, (void *)&ids[i]);
    }

    for(int i = 0; i < num; i++)
        pthread_join(p[i], NULL);

    sem_destroy(&wrt);
    sem_destroy(&mutex);
    sem_destroy(&readTry);
    sem_destroy(&mutex2);
    return 0;
}

void *reader(void *arg)
{
    int id = *(int *)arg;
    for(int i = 0; i < 3; i++)
    {
        sem_wait(&readTry);         // blocked if a writer is waiting
        sem_wait(&mutex);
        readCnt++;
        if(readCnt == 1) sem_wait(&wrt);
        sem_post(&mutex);
        sem_post(&readTry);

        printf("Reader %d is reading...\n", id);

        sem_wait(&mutex);
        readCnt--;
        if(readCnt == 0) sem_post(&wrt);
        sem_post(&mutex);
    }
    return NULL;
}

void *writer(void *arg)
{
    int id = *(int *)arg;
    for(int i = 0; i < 3; i++)
    {
        sem_wait(&mutex2);
        writeCnt++;
        if(writeCnt == 1) sem_wait(&readTry);  // first writer blocks new readers
        sem_post(&mutex2);

        sem_wait(&wrt);          // two writers can't operate t once
        printf("Writer %d is writing...\n", id);
        sem_post(&wrt);

        sem_wait(&mutex2);
        writeCnt--;
        if(writeCnt == 0) sem_post(&readTry);  // last writer unblocks readers
        sem_post(&mutex2);
    }
    return NULL;
}