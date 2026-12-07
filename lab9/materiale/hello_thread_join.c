#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <errno.h>
#include <unistd.h>

void *hello_thread(void *v) {
    char *who = (char *)v;
    printf("thread secundar: BUNASIUA, %s!\n", who);
    
    // intarziere pt a evidentia ordinea de executie
    sleep(1); 
    return NULL;
}

int main() {
    pthread_t thr;
    void *result;
    
    printf("thread principal: crearea thread-ului secundar\n");

    if (pthread_create(&thr, NULL, hello_thread, "POSIX") != 0) {
        perror("pthread_create");
        return errno;
    }

    printf("thread principal: thread-ul a fost lansat, se asteapta terminarea lui\n");

    // asteptarea terminarii thread-ului cu pthread_join
    // thread-ul principal se blocheaza aici pana cand 'thr' se finalizeaza
    if (pthread_join(thr, &result) != 0) {
        perror("Eroare la pthread_join");
        return errno;
    }
    
    if (result == NULL) {
        printf("thread principal: GATA cu thread-ul secundar\n");
    }

    printf("thread principal: GATA de tot\n");
    
    return 0;
}