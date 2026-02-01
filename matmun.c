#include <stdio.h>
#include <omp.h>

#define SIZE 300

int main(void)
{
    int r, c, t;
    double mat1[SIZE][SIZE];
    double mat2[SIZE][SIZE];
    double result[SIZE][SIZE];

    /* Initialize matrices */
    for (r = 0; r < SIZE; r++)
    {
        for (c = 0; c < SIZE; c++)
        {
            mat1[r][c] = 1.0;
            mat2[r][c] = 1.0;
            result[r][c] = 0.0;
        }
    }

    double t_start = omp_get_wtime();

    #pragma omp parallel for private(c, t)
    for (r = 0; r < SIZE; r++)
    {
        for (c = 0; c < SIZE; c++)
        {
            double temp = 0.0;
            for (t = 0; t < SIZE; t++)
            {
                temp += mat1[r][t] * mat2[t][c];
            }
            result[r][c] = temp;
        }
    }

    double t_end = omp_get_wtime();

    printf("Matrix multiplication time: %lf seconds\n", t_end - t_start);

    return 0;
}
