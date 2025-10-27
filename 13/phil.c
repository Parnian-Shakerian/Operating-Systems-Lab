#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <unistd.h>

#define N 5
#define EATING 0
#define HUNGRY 1
#define THINKING 2

int state[N];
int phil[N] = {0, 1, 2, 3, 4};
sem_t mutex;
sem_t philosopher_semaphore[N];

void test(int phnum)
{
    if (state[phnum] == HUNGRY &&
        state[(phnum + 4) % N] != EATING &&
        state[(phnum + 1) % N] != EATING)
    {
        state[phnum] = EATING;
        sleep(2);

        printf("Philosopher %d takes fork %d and %d\n",
               phnum + 1, (phnum + 4) % N + 1, phnum + 1);
        printf("Philosopher %d is eating\n", phnum + 1);
        sem_post(&philosopher_semaphore[phnum]);
    }
}

void pickup_fork(int phnum)
{
    sem_wait(&mutex);
    state[phnum] = HUNGRY;
    printf("Philosopher %d is hungry\n", phnum + 1);
    test(phnum);
    sem_post(&mutex);
    sem_wait(&philosopher_semaphore[phnum]);
    sleep(1);
}

void putdown_fork(int phnum)
{
    sem_wait(&mutex);
    state[phnum] = THINKING;
    printf("Philosopher %d putting fork %d and %d down\n", phnum + 1, (phnum + 4) % N + 1, phnum + 1);
    printf("Philosopher %d is thinking\n", phnum + 1);
    test((phnum + 4) % N);
    test((phnum + 1) % N);
    sem_post(&mutex);
}

void *philosopher(void *num)
{
    while (1)
    {
        int *i = num;
        sleep(1);
        pickup_fork(*i);
        putdown_fork(*i);
    }
}

int main()
{
    pthread_t tid[N];

    sem_init(&mutex, 0, 1);
    for (int i = 0; i < N; i++)
        sem_init(&philosopher_semaphore[i], 0, 0);

    for (int i = 0; i < N; i++)
        pthread_create(&tid[i], NULL, philosopher, &phil[i]);

    for (int i = 0; i < N; i++)
        pthread_join(tid[i], NULL);

    return 0;
}
