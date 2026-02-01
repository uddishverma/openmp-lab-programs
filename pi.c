#include <stdio.h>
#include <omp.h>

#define N 1000000

int main(void)
{
    int index;
    double width, value;
    double total = 0.0, result;

    width = 1.0 / (double)N;

    double t1 = omp_get_wtime();

    #pragma omp parallel for reduction(+:total) private(value)
    for (index = 0; index < N; index++)
    {
        value = (index + 0.5) * width;
        total += 4.0 / (1.0 + value * value);
    }

    result = total * width;

    double t2 = omp_get_wtime();

    printf("Calculated PI value: %lf\n", result);
    printf("Execution time: %lf seconds\n", t2 - t1);

    return 0;
}
