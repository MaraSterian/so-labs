#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

pthread_mutex_t mtx;       // protejeaza ready
pthread_cond_t cond;       // asteapta conditia
int ready = 0;             // conditia logica: 0 = nu e gata, 1 = e gata
int data_produced = 0;     // datele productorului

// thread ul care semnaleaza
void *producer(void *arg) {

    pthread_mutex_lock(&mtx); 

    printf("Producatorul produce...\n");
    data_produced = 42; 
    ready = 1;

    // semnalizarea
    // pthread_cond_signal(&cond);       // trezeste UN singur thread
    pthread_cond_broadcast(&cond);    // trezeste TOATE thread-urile
    printf("Producatorul a trimis semnalul!\n");

    pthread_mutex_unlock(&mtx);

    return NULL;
}

// thread ul care asteapta
void *consumer(void *arg) {
    printf("Consumatorul asteapta...\n");
    
    pthread_mutex_lock(&mtx);

    // pentru a evita treziri false - spurious wakeups
    while (!ready) {
        printf("Conditia e falsa, consumatorul asteapta...\n");
        
        pthread_cond_wait(&cond, &mtx);
        
        printf("Consumatorul a fost trezit si re-verifica conditia...\n");
    }

    printf("Conditie okay, consumatorul a primit datele: %d\n", data_produced);

    pthread_mutex_unlock(&mtx);

    return NULL;
}

int main() {

    pthread_mutex_init(&mtx, NULL);
    pthread_cond_init(&cond, NULL);

    pthread_t p_thread, c1_thread, c2_thread;

    pthread_create(&c1_thread, NULL, consumer, NULL);
    pthread_create(&c2_thread, NULL, consumer, NULL);
    
    sleep(1); 

    pthread_create(&p_thread, NULL, producer, NULL);

    pthread_join(p_thread, NULL);
    pthread_join(c1_thread, NULL);
    pthread_join(c2_thread, NULL);

    pthread_mutex_destroy(&mtx);
    pthread_cond_destroy(&cond);

    return 0;
}