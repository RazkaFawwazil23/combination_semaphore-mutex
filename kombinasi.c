#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>


int counter = 0;


pthread_mutex_t mutex;
sem_t semaphore;


void* threadA_function(void* arg) {
   
    for (int i = 0; i < 5; i++) {
       
        sem_wait(&semaphore);         
        pthread_mutex_lock(&mutex);   

       
        counter += 1;

    
        printf("Thread A menambah +1. Nilai Counter: %d\n", counter);

        pthread_mutex_unlock(&mutex); 
        sem_post(&semaphore);         
    
    }
    return NULL;
}


void* threadB_function(void* arg) {

    for (int i = 0; i < 5; i++) {
        
        sem_wait(&semaphore);         
        pthread_mutex_lock(&mutex);   

      
        counter += 2;

 
        printf("Thread B menambah +2. Nilai Counter: %d\n", counter);

        pthread_mutex_unlock(&mutex); 
        sem_post(&semaphore);         
      
    }
    return NULL;
}

int main() {

    pthread_mutex_init(&mutex, NULL);

  
    sem_init(&semaphore, 0, 1);

    
    pthread_t tidA, tidB;
    pthread_create(&tidA, NULL, threadA_function, NULL);
    pthread_create(&tidB, NULL, threadB_function, NULL);

    
    pthread_join(tidA, NULL);
    pthread_join(tidB, NULL);

    
    pthread_mutex_destroy(&mutex);
    sem_destroy(&semaphore);

    printf("\nNilai akhir counter: %d\n", counter);

    return 0;
}