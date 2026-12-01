#include <stdio.h>
#include <omp.h>

int main() {
    int num_threads = 0;
    #pragma omp parallel
    {
        #pragma omp single
        num_threads = omp_get_num_threads();
    }
    printf("Running with %d threads.\n\n", num_threads);

    // ==========================================
    // Code Segment A
    // ==========================================
    int sumA = 0;
    long long countA_line1 = 0;

    double startA = omp_get_wtime();
    #pragma omp parallel for
    for (int r = 1; r <= 100000; r++) {
        #pragma omp atomic
        sumA = sumA + r;

        #pragma omp atomic
        countA_line1++; // Count execution of commented line
    }
    double endA = omp_get_wtime();
    printf("Segment A Time: %.3f ms\n", (endA - startA) * 1000.0);
    printf("Segment A - Inner loop line runs: %lld times\n\n", countA_line1);

    // ==========================================
    // Code Segment B
    // ==========================================
    int sumB = 0;
    long long countB_line1 = 0; // line before loop
    long long countB_line2 = 0; // line inside loop
    long long countB_line3 = 0; // line after loop

    double startB = omp_get_wtime();
    #pragma omp parallel
    {
        int local_sum = 0;

        #pragma omp atomic
        countB_line1++;

        #pragma omp for
        for (int r = 1; r <= 100000; r++) {
            local_sum += r;

            #pragma omp atomic
            countB_line2++;
        }

        #pragma omp atomic
        sumB += local_sum;

        #pragma omp atomic
        countB_line3++;
    }
    double endB = omp_get_wtime();
    printf("Segment B Time: %.3f ms\n", (endB - startB) * 1000.0);
    printf("Segment B - Line before loop runs: %lld times (N_threads)\n", countB_line1);
    printf("Segment B - Inner loop line runs:  %lld times\n", countB_line2);
    printf("Segment B - Line after loop runs:  %lld times (N_threads)\n\n", countB_line3);

    // ==========================================
    // Code Segment C
    // ==========================================
    int sumC = 0;

    double startC = omp_get_wtime();
    #pragma omp parallel for reduction(+: sumC)
    for (int r = 1; r <= 100000; r++) {
        sumC += r;
    }
    double endC = omp_get_wtime();
    printf("Segment C Time: %.3f ms\n", (endC - startC) * 1000.0);

    return 0;
}
