#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define COUNT_THREADS 5



pthread_mutex_t chopsticks[COUNT_THREADS]  ; 
pthread_t threads[COUNT_THREADS];


void *EatingAndThinking(void *_arg)
{
	int id = *((int*)_arg);
    int a= id ; 
    int b= (id+1)%COUNT_THREADS; 
    
    while (1) {
        // Think
        printf("Philosopher %d is thinking.\n", id );
        usleep(rand() % 1000000);

        pthread_mutex_lock(&chopsticks[a]);
        pthread_mutex_lock(&chopsticks[b]);
        // Eat
        printf("philosopher %d is eating using chopsticks[%d] and chopsticks[%d]!!\n" , id , a , b ) ; 
        usleep(rand() % 1000000);
        // Put down forks
        pthread_mutex_unlock(&chopsticks[b]);
        pthread_mutex_unlock(&chopsticks[a]);
    }
    // philosopher is eating ; 
	pthread_exit(NULL);
    //return NULL;
}

int main()
{
	for(int i=0 ; i< COUNT_THREADS ; i++ )
    {
        if (pthread_mutex_init(&chopsticks[i], NULL) != 0){
            fprintf(stderr, "Mutex initialization failed\n");
            return 1;
        }    
    }
    int ids[COUNT_THREADS] ; 
    for (int i = 0; i < COUNT_THREADS; i++) {
		ids[i] = i ; 
	}
	for (int i = 0; i < COUNT_THREADS; i++) {
		pthread_create(&threads[i], NULL, EatingAndThinking, (void *)&ids[i]);
	}

	for (int i = 0; i < COUNT_THREADS; i++)
		pthread_join(threads[i], NULL);


    for(int i=0 ; i< COUNT_THREADS ; i++ )
    {
	    pthread_mutex_destroy(&chopsticks[i]);
    }

	return 0;
}
