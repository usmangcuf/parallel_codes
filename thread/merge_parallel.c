#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 4  // Define the number of threads

// Structure to pass data to threads
typedef struct {
    int *array;
    int left;
    int right;
} ThreadArgs;

// Merge function for merging two sorted halves
void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int L[n1], R[n2];

    // Copy data to temp arrays L[] and R[]
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int i = 0; i < n2; i++)
        R[i] = arr[mid + 1 + i];

    // Merge the temp arrays back into arr[left..right]
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    // Copy the remaining elements of L[], if any
    while (i < n1)
        arr[k++] = L[i++];

    // Copy the remaining elements of R[], if any
    while (j < n2)
        arr[k++] = R[j++];
}

// Standard Merge Sort function
void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;

        // Sort first and second halves
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);

        // Merge sorted halves
        merge(arr, left, mid, right);
    }
}

// Wrapper function for multi-threaded merge sort
void *parallelMergeSort(void *args) {
    ThreadArgs *data = (ThreadArgs *)args;
    int left = data->left;
    int right = data->right;
    int *arr = data->array;

    if (left < right) {
        int mid = left + (right - left) / 2;

        // Create thread arguments for left and right subarrays
        pthread_t thread1, thread2;
        ThreadArgs leftArgs = {arr, left, mid};
        ThreadArgs rightArgs = {arr, mid + 1, right};

        // Create threads for sorting left and right halves
        pthread_create(&thread1, NULL, parallelMergeSort, &leftArgs);
        pthread_create(&thread2, NULL, parallelMergeSort, &rightArgs);

        // Wait for both threads to finish
        pthread_join(thread1, NULL);
        pthread_join(thread2, NULL);

        // Merge sorted halves
        merge(arr, left, mid, right);
    }

    return NULL;
}

// Driver function
int main() {
    int arr[] = {38, 27, 43, 3, 9, 82, 10, 15, 20, 25, 30, 35};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    // Prepare thread argument
    ThreadArgs args = {arr, 0, n - 1};

    // Create the main sorting thread
    pthread_t mainThread;
    pthread_create(&mainThread, NULL, parallelMergeSort, &args);
    pthread_join(mainThread, NULL);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    return 0;
}
