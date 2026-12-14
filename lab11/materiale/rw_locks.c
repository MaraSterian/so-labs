#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define N 16
#define NUM_READERS 5
#define NUM_WRITERS 2

int a[N]; // resursa partajata
pthread_rwlock_t rw;

void *reader(void *v)
{
    long id = (long)v;
    
    printf("Cititor %ld: Incearca sa citeasca...\n", id);

    // se blocheaza pentru citire: permite doar accesul cititorilor la resursa
    pthread_rwlock_rdlock(&rw);

    int x = a[0];
    printf("Cititor %ld: CITESTE valoarea: %d\n", id, x);
    sleep(1);

    pthread_rwlock_unlock(&rw);

    printf("Cititor %ld: A terminat de citit.\n", id);
    return NULL;
}

void *writer(void *v)
{
    long id = (long)v;
    
    printf("\nScriitor %ld: Incearca sa scrie...\n", id);

    // se blocheaza pt scriere
    pthread_rwlock_wrlock(&rw);

    a[0]++;
    printf("Scriitor %ld: SCRIE. Noua valoare este: %d\n", id, a[0]);

    pthread_rwlock_unlock(&rw);

    printf("Scriitor %ld: A terminat de scris.\n\n", id);
    return NULL;
}

int main() {

    pthread_rwlock_init(&rw, NULL);
    a[0] = 100;

    pthread_t readers[NUM_READERS];
    pthread_t writers[NUM_WRITERS];

    for (int i = 0; i < NUM_READERS; i++) {
        pthread_create(&readers[i], NULL, reader, (void *)(long)(i + 1));
    }
    sleep(1);

    for (int i = 0; i < NUM_WRITERS; i++) {
        pthread_create(&writers[i], NULL, writer, (void *)(long)(i + 1));
    }
    
    for (int i = 0; i < NUM_READERS; i++) {
        pthread_join(readers[i], NULL);
    }
    for (int i = 0; i < NUM_WRITERS; i++) {
        pthread_join(writers[i], NULL);
    }

    printf("Gata cu cititul si scrisul\n");
    printf("Valoarea finala: %d\n", a[0]);

    pthread_rwlock_destroy(&rw);

    return 0;
}