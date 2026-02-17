#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define N 800
#define EPSILON 1.0
#define SIGMA 1.0
double x[N], y[N], z[N];
double fx[N], fy[N], fz[N];

int main() {

    srand(0);

    for(int i=0;i<N;i++){
        x[i]=rand()%100/10.0;
        y[i]=rand()%100/10.0;
        z[i]=rand()%100/10.0;
    }

    double energy=0;
    clock_t start=clock();

    for(int i=0;i<N;i++){
        fx[i]=fy[i]=fz[i]=0;

        for(int j=i+1;j<N;j++){

            double dx=x[i]-x[j];
            double dy=y[i]-y[j];
            double dz=z[i]-z[j];

            double r2=dx*dx+dy*dy+dz*dz;
            if(r2 < 0.0001) continue;
            double r6=pow(SIGMA*SIGMA/r2,3);
            double r12=r6*r6;

            double force=24*EPSILON*(2*r12-r6)/r2;

            fx[i]+=force*dx;
            fy[i]+=force*dy;
            fz[i]+=force*dz;

            energy+=4*EPSILON*(r12-r6);
        }
    }

    double time=(double)(clock()-start)/CLOCKS_PER_SEC;
    printf("Energy=%lf\nTime=%lf sec\n",energy,time);
}
