#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <pthread.h>

#define NTHRS 2 // nr. threads
#define ITERS 1000000

long count_unsafe = 0;
long count_safe = 0;
pthread_mutex_t mtx;

void *worker(void *arg)
{
	for (int i = 0; i < ITERS; i++) { // counter pana la 1 mil
		count_unsafe++;            // race condition 

		pthread_mutex_lock(&mtx);
		count_safe++;              // zona critica 
		pthread_mutex_unlock(&mtx);
	}
	return NULL;
}

int main(void)
{
	pthread_t thr[NTHRS];

	if (pthread_mutex_init(&mtx, NULL)) {
		perror(NULL);
		return errno;
	}

	for (int i = 0; i < NTHRS; i++)
		if (pthread_create(&thr[i], NULL, worker, NULL)) {
			perror(NULL);
			return errno;
		}

	for (int i = 0; i < NTHRS; i++)
		pthread_join(thr[i], NULL);

	printf("Asteptat:     %d\n", NTHRS * ITERS);
	printf("Fara mutex:   %ld\n", count_unsafe);
	printf("Cu mutex:     %ld\n", count_safe);

	pthread_mutex_destroy(&mtx);
	return 0;
}