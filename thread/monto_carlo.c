#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>

#define NUM_POINTS 1000000  // Total number of points to generate
#define NUM_THREADS 4      // Number of threads to use for parallelism

// Structure to hold the data passed to each thread
typedef struct {
    int start;
    int end;
    int inside_circle;
    FILE *fp_inside;
    FILE *fp_outside;
} thread_data_t;

// Function to generate a random point and check if it's inside the unit circle
int is_point_inside_circle() {
    double x = (rand() / (double)RAND_MAX) * 2.0 - 1.0;  // Random x between -1 and 1
    double y = (rand() / (double)RAND_MAX) * 2.0 - 1.0;  // Random y between -1 and 1
    return (x * x + y * y <= 1.0);  // Check if point is inside the unit circle
}

// Function for each thread to process a portion of points
void* monte_carlo_thread(void *arg) {
    thread_data_t *data = (thread_data_t*) arg;
    int local_inside_circle = 0;

    // Generate random points and check if they lie inside the circle
    for (int i = data->start; i < data->end; i++) {
        if (is_point_inside_circle()) {
            local_inside_circle++;
            fprintf(data->fp_inside, "%lf %lf\n", (rand() / (double)RAND_MAX) * 2.0 - 1.0, (rand() / (double)RAND_MAX) * 2.0 - 1.0);  // inside circle
        } else {
            fprintf(data->fp_outside, "%lf %lf\n", (rand() / (double)RAND_MAX) * 2.0 - 1.0, (rand() / (double)RAND_MAX) * 2.0 - 1.0);  // outside circle
        }
    }

    data->inside_circle = local_inside_circle;
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    int points_per_thread = NUM_POINTS / NUM_THREADS;
    int total_inside_circle = 0;

    FILE *fp_inside = fopen("inside_points.dat", "w");
    FILE *fp_outside = fopen("outside_points.dat", "w");

    if (fp_inside == NULL || fp_outside == NULL) {
        perror("Error opening file");
        return 1;
    }

    // Create threads to perform the Monte Carlo simulation
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].start = i * points_per_thread;
        thread_data[i].end = (i + 1) * points_per_thread;
        thread_data[i].inside_circle = 0;
        thread_data[i].fp_inside = fp_inside;
        thread_data[i].fp_outside = fp_outside;
        pthread_create(&threads[i], NULL, monte_carlo_thread, (void*)&thread_data[i]);
    }

    // Wait for threads to finish and accumulate results
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_inside_circle += thread_data[i].inside_circle;
    }

    // Estimate pi
    double pi_estimate = ((double)total_inside_circle / NUM_POINTS) * 4.0;
    printf("Estimated value of Pi = %f\n", pi_estimate);

    fclose(fp_inside);
    fclose(fp_outside);

    // Plot the results using gnuplot
    printf("Visualizing results with gnuplot...\n");

    // Generate the gnuplot commands
    FILE *gnuplot = popen("gnuplot -persistent", "w");
    if (gnuplot == NULL) {
        perror("Error opening gnuplot");
        return 1;
    }

    fprintf(gnuplot, "set title 'Monte Carlo Simulation for Pi Estimation'\n");
    fprintf(gnuplot, "set xlabel 'X'\n");
    fprintf(gnuplot, "set ylabel 'Y'\n");
    fprintf(gnuplot, "set xrange [-1:1]\n");
    fprintf(gnuplot, "set yrange [-1:1]\n");
    fprintf(gnuplot, "plot 'inside_points.dat' with points pt 7 ps 0.5 lc rgb 'blue','outside_points.dat' with points pt 7 ps 0.5 lc rgb 'red'\n");
    
    fclose(gnuplot);

    return 0;
}
