#define num 10;

sem_t chopsticks[num+1];

void *philosopher(void *arg)
{
    int n = *(int *)n;
    // Think
    sem_wait(&chopsticks[n]);
    sem_wait(&chopstick[n+1]);
    // Eat
    sem_post(&chopstick[n]);
    sem_post(&chopstick[n+1]);
}

pthread_create(p[i], NULL, philosopher, &ids[i]);