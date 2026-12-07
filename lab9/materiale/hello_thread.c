#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <errno.h>
#include <unistd.h> // Pentru sleep()

// functia care va fi executata de noul thread
// void *(*start_routine)(void *)
void *hello_thread_func(void *arg) {
    char *message = (char *)arg; // mesajul transmis ca argument
    printf("thread-ul nou:\n");
    sleep(1);
    printf("Bunasiua din thread! Mesajul primit: %s\n", message);
    printf("FINISHED\n");
    return NULL;
}

int main() {
    pthread_t thread_id;
    char *message = "POSIX threads";

    printf("thread principal\n");

    // &thread_id, NULL (pentru atribute implicite), 
    // functia de start, argumentul pentru functie
    if (pthread_create(&thread_id, NULL, hello_thread_func, (void *)message) != 0) {
        perror("pthread_create");
        return errno;
    }

    // thread-ul nou ruleaza acum concurent cu thread-ul principal.
    printf("thread principal: thread-ul nou (ID: %lu).\n", (unsigned long)thread_id);
    
    // fara pthread_join, programul principal se va termina imediat
    // sleep(2) pentru a permite thread-ului nou sa apuce sa se execute
    sleep(2); 

    printf("thread principal: GATA\n");
    return 0;
}