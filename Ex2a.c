#include <stdio.h>
#include <math.h>
#include <omp.h>

int main() 
{
    long long N = 10000000; // N = 10,000,000
    double S = 0.0;
    double start_time, end_time, elapsed_time;
    int num_threads;

    printf("Enter number of threads: ");
    if (scanf("%d", &num_threads) != 1 || num_threads < 1) 
    {
        num_threads = 4; // Default to 4 threads
    }

    omp_set_num_threads(num_threads);

    start_time = omp_get_wtime();

    #pragma omp parallel
    {
        double local_sum = 0.0;

        #pragma omp for
        for (long long i = 1; i <= N; i++) 
        {
            // Term: i - i^2 + sqrt(2 * (i + 1))
            double term = (double)i - ((double)i * (double)i) + sqrt(2.0 * ((double)i + 1.0));
            local_sum += term;
        }

        // Critical Section: Protect updates to the global sum
        #pragma omp critical
        {
            S += local_sum;
        }
    }

    end_time = omp_get_wtime();
    elapsed_time = end_time - start_time;

    printf("\n============================================\n");
    printf(" Parallel Summation using CRITICAL SECTION  \n");
    printf("============================================\n");
    printf("Threads Used   : %d\n", num_threads);
    printf("Sum Result (S) : %.6f\n", S);
    printf("Execution Time : %.6f seconds\n", elapsed_time);

    return 0;
}
