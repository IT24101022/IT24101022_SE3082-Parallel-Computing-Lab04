#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <omp.h>

#define TOTAL_SAMPLES 10000000LL

int main() {
    long long circle_points = 0;
    long long square_points = TOTAL_SAMPLES;
    double pi;

    double tstart, tstop, tcalc;

    int num_threads = 8;
    omp_set_num_threads(num_threads);
    printf("Running Monte Carlo Pi Estimation with %d threads (Critical Section)...\n", num_threads);

    // Start timing
    tstart = omp_get_wtime();

    #pragma omp parallel
    {
        // Thread-safe seed generation for rand_r()
        unsigned int seed = (unsigned int)time(NULL) ^ omp_get_thread_num();
        long long local_circle_points = 0;

        #pragma omp for
        for (long long i = 0; i < TOTAL_SAMPLES; i++) {
            double rand_x = (double)rand_r(&seed) / RAND_MAX;
            double rand_y = (double)rand_r(&seed) / RAND_MAX;

            double origin_dist = rand_x * rand_x + rand_y * rand_y;

            if (origin_dist <= 1.0) {
                local_circle_points++;
            }
        }

        // Mutex / Critical Section to update global tally
        #pragma omp critical
        {
            circle_points += local_circle_points;
        }
    }

    tstop = omp_get_wtime();

    // Time in milliseconds
    tcalc = (tstop - tstart) * 1000.0;

    // Estimate Pi
    pi = (4.0 * circle_points) / square_points;

    // Output Results
    printf("\n============================================\n");
    printf(" Monte Carlo Pi (Critical Section)          \n");
    printf("============================================\n");
    printf("Total Samples            : %lld\n", square_points);
    printf("Points Inside Circle     : %lld\n", circle_points);
    printf("Final Estimation of Pi   : %.6f\n", pi);
    printf("Calculation Time (tcalc) : %.3f ms\n", tcalc);

    return 0;
}

