#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <errno.h>

// thread nou care returneaza o suma
void *calculate_sum(void *arg) {
    int *data = (int *)arg;
    int a = data[0];
    int b = data[1];
    int sum = a + b;
    
    printf("thread nou: %d + %d = %d \n", a, b, sum);
    
    // cast int to void *
    return (void *)(long)sum;
}

int main() {
    pthread_t thread_id;
    int args[] = {100, 200}; // argumentele
    void *thread_result_ptr; // pointer pt valoarea rezultatului

    if (pthread_create(&thread_id, NULL, calculate_sum, (void *)args) != 0) {
        perror("pthread_create");
        return errno;
    }

    // asteptam thread-ul si preluam valoarea in thread_result_ptr
    if (pthread_join(thread_id, &thread_result_ptr) != 0) {
        perror("pthread_join");
        return errno;
    }

    // convertim pointer-ul inapoi la int, pentru a extrage valoarea care a fost transmisa direct in pointer
    int final_sum = (int)(long)thread_result_ptr;
    
    printf("thread principal: GATA\n");
    printf("valoarea preluata (100+200) este: %d\n", final_sum);

    return 0;
}