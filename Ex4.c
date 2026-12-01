#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define TOTAL_RUNS 10
#define WARMUP_RUNS 3
#define TOTAL_STEPS 100000000LL

int main() {
    int choice;

    // Prompt user to select synchronization method
    printf("=====================================================\n");
    printf(" Select Synchronization Method for Pi Calculation   \n");
    printf("=====================================================\n");
    printf("1. Critical Section (#pragma omp critical)\n");
    printf("2. Atomic Section   (#pragma omp atomic)\n");
    printf("Enter choice (1 or 2): ");
    
    if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2)) {
        printf("Invalid choice! Defaulting to Atomic Section (2).\n");
        choice = 2;
    }

    double total_sum = 0.0;
    double calculated_pi = 0.0;
    
    // Variables demonstrating requested OpenMP data-sharing clauses
    long long N = TOTAL_STEPS;          // shared across threads
    double step = 1.0 / (double)N;     // firstprivate initialization constant
    
    double run_times[TOTAL_RUNS];
    double sum_valid_times = 0.0;

    printf("\n=====================================================\n");
    printf(" Exercise 4: OpenMP Pi Calculation                  \n");
    printf("=====================================================\n");
    printf("Synchronization    : %s\n", (choice == 1) ? "CRITICAL SECTION" : "ATOMIC SECTION");
    printf("Total Steps        : %lld\n", N);
    printf("Active Thread Count: %d\n", omp_get_max_threads());
    printf("-----------------------------------------------------\n");

    for (int run = 0; run < TOTAL_RUNS; run++) {
        total_sum = 0.0;

        double tstart = omp_get_wtime();

        if (choice == 1) {
            // Option 1: Critical Section
            #pragma omp parallel shared(N, total_sum) firstprivate(step)
            {
                double local_sum = 0.0; // Private to thread
                double x;               // Private to thread

                #pragma omp for
                for (long long i = 1; i <= N; i++) {
                    x = ((double)i - 0.5) * step;
                    local_sum += 1.0 / (1.0 + x * x);
                }

                #pragma omp critical
                {
                    total_sum += local_sum;
                }
            }
        } else {
            // Option 2: Atomic Section
            #pragma omp parallel shared(N, total_sum) firstprivate(step)
            {
                double local_sum = 0.0; // Private to thread
                double x;               // Private to thread

                #pragma omp for
                for (long long i = 1; i <= N; i++) {
                    x = ((double)i - 0.5) * step;
                    local_sum += 1.0 / (1.0 + x * x);
                }

                #pragma omp atomic
                total_sum += local_sum;
            }
        }

        double tstop = omp_get_wtime();
        
        // Time in milliseconds
        double tcalc = (tstop - tstart) * 1000.0;
        run_times[run] = tcalc;

        calculated_pi = 4.0 * step * total_sum;

        if (run < WARMUP_RUNS) {
            printf("Run %2d (Warm-up) : %.3f ms | Pi: %.10f\n", run + 1, tcalc, calculated_pi);
        } else {
            printf("Run %2d (Sampled) : %.3f ms | Pi: %.10f\n", run + 1, tcalc, calculated_pi);
            sum_valid_times += tcalc;
        }
    }

    // Average time excluding warm-up runs (Runs 4 to 10)
    double avg_time = sum_valid_times / (TOTAL_RUNS - WARMUP_RUNS);

    printf("-----------------------------------------------------\n");
    printf("Average Execution Time (Excl. Warm-up): %.3f ms\n", avg_time);
    printf("=====================================================\n\n");

    return 0;
}
