#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 4

int buffer[BUFFER_SIZE];
int count = 0;  // Number of items in the buffer
int in = 0;     // Index to insert items
int out = 0;    // Index to remove items

pthread_mutex_t lock;

void *writer(void *arg);
void *reader(void *arg);

int main() {

    int reader_id = 0 ; 
    int writer_id = 1 ; 
    pthread_mutex_init(&lock, NULL);
    pthread_t writer_thread, reader_thread;

    pthread_create(&reader_thread, NULL, reader, (void*)&reader_id);
    pthread_create(&writer_thread, NULL, writer, (void*)&writer_id);

    pthread_join(writer_thread, NULL);
    pthread_join(reader_thread, NULL);
    pthread_mutex_destroy(&lock);
    return 0;
}

void *writer(void *arg) {
    int *id = (int*)(arg) ;
    for(int i=0 ; i < 6 ; i++ ){
        pthread_mutex_lock(&lock);
        // Wait if the buffer is full
        while (count == BUFFER_SIZE) {
            printf("Buffer is full. Writer is waiting...\n");
            pthread_mutex_unlock(&lock);
            usleep(100);
            pthread_mutex_lock(&lock);
        }
        printf("Writer : PID = %d Last Count= %d\n", (*id) , count ) ; 
        count++;
        pthread_mutex_unlock(&lock);
        sleep(1);
    }
    pthread_exit(NULL);
}

void *reader(void *arg) {
    int *id = (int*)(arg) ; 
    for (int i = 0; i < 6 ; i++) {
        pthread_mutex_lock(&lock);
        // Wait if the buffer is empty
        while (count == 0) {
            printf("Buffer is empty. Reader is waiting...\n");
            pthread_mutex_unlock(&lock);
            usleep(100);
            pthread_mutex_lock(&lock);
        }
        printf("reader : PID = %d Last Count= %d\n", (*id) , count  );
        count--;
        pthread_mutex_unlock(&lock);
        sleep(2);
    }
    
    pthread_exit(NULL);
}
