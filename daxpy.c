#include <stdio.h>
#include <omp.h>

#define SIZE 65536

int main(void)
{
    int idx;
    double scalar = 2.0;
    double X[SIZE], Y[SIZE];

    /* Initialize arrays */
    for (idx = 0; idx < SIZE; idx++)
    {
        X[idx] = 1.0;
        Y[idx] = 2.0;
    }

    double t_start = omp_get_wtime();

    #pragma omp parallel for schedule(static)
    for (idx = 0; idx < SIZE; idx++)
    {
        X[idx] = (scalar * X[idx]) + Y[idx];
    }

    double t_end = omp_get_wtime();

    printf("Execution time: %lf seconds\n", t_end - t_start);

    return 0;
}
