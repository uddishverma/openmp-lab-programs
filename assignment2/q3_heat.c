#include <stdio.h>
#include <omp.h>

#define N 800
#define STEPS 700

double grid[N][N];
double newgrid[N][N];

int main(){

    int i,j,step;

    // Initial temperature (room temp)
    for(i=0;i<N;i++){
        for(j=0;j<N;j++){
            grid[i][j]=25.0;
        }
    }

    // Heat source in center
    grid[N/2][N/2]=500.0;

    double start=omp_get_wtime();

    // Simulation iterations
    for(step=0;step<STEPS;step++){

        // Compute next temperature
#pragma omp parallel for private(j) schedule(static)
        for(i=1;i<N-1;i++){
            for(j=1;j<N-1;j++){
                newgrid[i][j] = ( grid[i+1][j]
                                + grid[i-1][j]
                                + grid[i][j+1]
                                + grid[i][j-1] ) / 4.0;
            }
        }

        // Copy back
#pragma omp parallel for private(j) schedule(static)
        for(i=1;i<N-1;i++){
            for(j=1;j<N-1;j++){
                grid[i][j]=newgrid[i][j];
            }
        }
    }

    double end=omp_get_wtime();

    printf("Execution Time = %lf sec\n",end-start);
    return 0;
}
