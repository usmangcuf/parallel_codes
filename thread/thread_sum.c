#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define ARRAY_SIZE 100
#define NUM_THREADS 10

int array[ARRAY_SIZE];
int partial_sums[NUM_THREADS] ={0}; 
pthread_t threads[NUM_THREADS];

typedef struct {
    int start;
    int end;
    int index;
} ThreadData;

void* sum_array(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int sum = 0;
    for (int i = data->start; i < data->end; i++) {
        sum += array[i];
    }
    partial_sums[data->index] = sum;
    pthread_exit(NULL);
}

int main() {
    // Initialize the array
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = i + 1;  // Example: 1 to 100
    }

    ThreadData thread_data[NUM_THREADS];
    int chunk_size = ARRAY_SIZE / NUM_THREADS;

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].start = i * chunk_size;
        thread_data[i].end = (i == NUM_THREADS - 1) ? ARRAY_SIZE : (i + 1) * chunk_size;
        thread_data[i].index = i;
        pthread_create(&threads[i], NULL, sum_array, (void*)&thread_data[i]);
    }



    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Compute the final sum
    int total_sum = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        total_sum += partial_sums[i];
    }

    printf("Total sum using Pthreads: %d\n", total_sum);
    return 0;
}
