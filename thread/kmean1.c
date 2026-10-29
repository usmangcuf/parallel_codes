#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <time.h>

#define NUM_THREADS 4  // Adjust based on available cores
#define MAX_ITER 100
#define NUM_POINTS 10
#define NUM_CLUSTERS 3

typedef struct {
    double x, y;
} Point;

typedef struct {
    int id;
    int num_points;
    int num_clusters;
    Point *points;
    Point *centroids;
    int *assignments;
} ThreadData;

void *assign_clusters(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    int start = (data->num_points / NUM_THREADS) * data->id;
    int end = (data->id == NUM_THREADS - 1) ? data->num_points : start + (data->num_points / NUM_THREADS);
    
    for (int i = start; i < end; i++) {
        double min_dist = INFINITY;
        int cluster = -1;
        for (int j = 0; j < data->num_clusters; j++) {
            double dx = data->points[i].x - data->centroids[j].x;
            double dy = data->points[i].y - data->centroids[j].y;
            double dist = dx * dx + dy * dy;
            if (dist < min_dist) {
                min_dist = dist;
                cluster = j;
            }
        }
        data->assignments[i] = cluster;
    }
    return NULL;
}

void update_centroids(Point *points, Point *centroids, int *assignments, int num_points, int num_clusters) {
    int *counts = calloc(num_clusters, sizeof(int));
    Point *sums = calloc(num_clusters, sizeof(Point));
    
    for (int i = 0; i < num_points; i++) {
        int cluster = assignments[i];
        sums[cluster].x += points[i].x;
        sums[cluster].y += points[i].y;
        counts[cluster]++;
    }
    
    for (int i = 0; i < num_clusters; i++) {
        if (counts[i] > 0) {
            centroids[i].x = sums[i].x / counts[i];
            centroids[i].y = sums[i].y / counts[i];
        }
    }
    
    free(counts);
    free(sums);
}

void kmeans(Point *points, int num_points, int num_clusters) {
    Point *centroids = malloc(num_clusters * sizeof(Point));
    int *assignments = malloc(num_points * sizeof(int));
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    
    srand(time(NULL));
    for (int i = 0; i < num_clusters; i++) {
        centroids[i] = points[rand() % num_points];
    }
    
    for (int iter = 0; iter < MAX_ITER; iter++) {
        for (int i = 0; i < NUM_THREADS; i++) {
            thread_data[i] = (ThreadData){i, num_points, num_clusters, points, centroids, assignments};
            pthread_create(&threads[i], NULL, assign_clusters, &thread_data[i]);
        }
        
        for (int i = 0; i < NUM_THREADS; i++) {
            pthread_join(threads[i], NULL);
        }
        
        update_centroids(points, centroids, assignments, num_points, num_clusters);
    }
    
    printf("Final Cluster Assignments:\n");
    for (int i = 0; i < num_points; i++) {
        printf("Point (%.2f, %.2f) -> Cluster %d\n", points[i].x, points[i].y, assignments[i]);
    }
    
    free(centroids);
    free(assignments);
}

int main() {
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start); // Start time

    // Code whose execution time is to be measured
   

    ;

    Point points[NUM_POINTS] = {{2.0, 3.0}, {3.0, 4.0}, {5.0, 6.0}, {8.0, 8.0}, {1.0, 2.0},
                                 {7.0, 8.0}, {9.0, 9.0}, {4.0, 5.0}, {6.0, 7.0}, {2.5, 3.5}};
    
    kmeans(points, NUM_POINTS, NUM_CLUSTERS);
     clock_gettime(CLOCK_MONOTONIC, &end); // End time
     double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("Time taken: %f seconds\n", elapsed);  
 return 0;
}
