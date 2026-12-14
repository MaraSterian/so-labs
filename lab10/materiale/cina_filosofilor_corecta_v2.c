#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <errno.h>
#include <unistd.h>
#include <semaphore.h>

#define N 5

sem_t chopsticks[N];

void *philosopher(void *arg) {
    long id = (long)arg;
    int left_chopstick = id;
    int right_chopstick = (id + 1) % N;

    while (1) {
        printf("Philosopher %ld is thinking...\n", id);
        sleep(1);

        int first, second;

        if (left_chopstick < right_chopstick) {
            first = left_chopstick;
            second = right_chopstick;
        }

        else {
            first = right_chopstick;
            second = left_chopstick;
        }

        

        printf("Philosopher %ld is trying to pick up the chopsticks...\n", id);
        sem_wait(&chopsticks[first]);
        sem_wait(&chopsticks[second]);

        printf("Philosopher %ld is eating...\n", id);
        sleep(1);

        printf("Philosopher %ld is putting down the chopsticks...\n", id);
        sem_post(&chopsticks[first]);
        sem_post(&chopsticks[second]);
    }
    return NULL;
}

int main()
{
    pthread_t threads[N];
    int result;

    // chopsticks semaphores
    for(long i = 0; i < N; i++) {
        if(sem_init(&chopsticks[i], 0, 1) != 0) {
            perror("sem_init");\
            return errno;
        }
    }

    // philosophers threads
    for(long i = 0; i < N; i++) {
        if(pthread_create(&threads[i], NULL, philosopher, (void *)i) != 0) {
            perror("pthread_create");
            return errno;
        }
    }

    // wait the philosopher threads
    for(long i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }

    // destroy semaphores
    for(long i = 0; i < N; i++) {
        sem_destroy(&chopsticks[i]);
    }

    return 0;
}
