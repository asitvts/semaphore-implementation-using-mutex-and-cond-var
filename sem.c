#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

// Global variable to be incremented by all threads
int glob_var = 1;

// Custom semaphore structure
typedef struct mySem {
	int counter;                    // Semaphore counter
	pthread_mutex_t mutex;         // Mutex for critical section
	pthread_cond_t cond;           // Condition variable for blocking/waking threads
} mySem;

// Initialize the semaphore with a starting value
void sem_init(mySem* sem, int startVal) {
	sem->counter = startVal;
	pthread_mutex_init(&sem->mutex, NULL);
	pthread_cond_init(&sem->cond, NULL);
}

// Destroy the semaphore and its associated resources
void sem_destroy(mySem* sem) {
	sem->counter = -1; // Optional: mark as destroyed
	pthread_mutex_destroy(&sem->mutex);
	pthread_cond_destroy(&sem->cond);
}

// Wait operation on semaphore (P operation)
void sem_wait(mySem* sem) {
	pthread_mutex_lock(&sem->mutex);

	// Wait until the counter is non-zero
	while (sem->counter == 0) {
		pthread_cond_wait(&sem->cond, &sem->mutex);
	}

	// Decrement counter after acquiring the semaphore
	sem->counter--;

	pthread_mutex_unlock(&sem->mutex);
}

// Post operation on semaphore (V operation)
void sem_post(mySem* sem) {
	pthread_mutex_lock(&sem->mutex);

	// Increment counter and signal waiting threads
	sem->counter++;
	pthread_cond_signal(&sem->cond);

	pthread_mutex_unlock(&sem->mutex);
}

// Thread function
void* func(void* arg) {

	mySem* sem = (mySem*)arg;


	// Wait for access to critical section
	sem_wait(sem);



	for (int i = 0; i < 50; i++) {
		printf("%d\n", glob_var);
		glob_var++;
	}


	// Release semaphore
	sem_post(sem);

	return NULL;
}

int main() {
	pthread_t threads[20];

	
	mySem* sem;
	sem = (mySem*)calloc(sizeof(mySem), 1);
	sem_init(sem, 1);	 // Initialize as binary semaphore
	

	
	for (int i = 0; i < 20; i++) {
		int ret = pthread_create(&threads[i], NULL, &func, (void*)sem);
		if (ret != 0) {
			printf("error creating thread %d continuing\n", i);
		}
	}
	

	
	for (int i = 0; i < 20; i++) {
		int ret = pthread_join(threads[i], NULL);
		if (ret != 0) {
			printf("error joining thread %d continuing\n", i);
		}
	}

	// Clean up semaphore and free memory
	sem_destroy(sem);
	free(sem);
	sem = NULL;

	return 0;
}







