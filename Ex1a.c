#include <stdio.h>
#include <omp.h>

int main() 
{
    long long total_steps = 100000000;
    double total_sum = 0.0;
    double calculated_pi;
    double start_time, end_time, elapsed_time;
    int requested_threads;

    printf("Please specify thread count: ");
    if (scanf("%d", &requested_threads) != 1 || requested_threads < 1) 
    {
        printf("Invalid entry. Proceeding with 4 threads by default.\n");
        requested_threads = 4;
    }

    omp_set_num_threads(requested_threads);

    start_time = omp_get_wtime();

    #pragma omp parallel
    {
        double local_sum = 0.0; // Private to each thread

        #pragma omp for
        for (long long k = 1; k <= total_steps; k++) 
        {
            double midpoint = (k - 0.5) / total_steps;
            local_sum += 1.0 / (1.0 + midpoint * midpoint);
        }

        // Only enter the critical section once per thread
        #pragma omp critical
        {
            total_sum += local_sum;
        }
    }

    calculated_pi = (4.0 / total_steps) * total_sum;

    end_time = omp_get_wtime();
    elapsed_time = end_time - start_time;

    printf("\n====================================\n");
    printf(" OpenMP Parallel Pi Calculation     \n");
    printf("====================================\n");
    printf("Thread Count  : %d\n", requested_threads);
    printf("Pi Estimate   : %.15f\n", calculated_pi);
    printf("Execution Time: %.6f seconds\n", elapsed_time);

    return 0;
}
