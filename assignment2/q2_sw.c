#include <stdio.h>
#include <string.h>
#include <omp.h>

#define N 1200
#define MATCH 2
#define MISMATCH -1
#define GAP -1

int H[N][N];

int max4(int a,int b,int c,int d){
    int m=a;
    if(b>m) m=b;
    if(c>m) m=c;
    if(d>m) m=d;
    return m;
}

int main(){

    // longer sequences -> necessary for speedup
    char A[1000],B[1000];
int i;
    for( i=0;i<900;i++){
    A[i]="ACGT"[i%4];
    B[i]="TGCA"[i%4];
}
A[900]='\0';
B[900]='\0';

    int n=strlen(A);
    int m=strlen(B);

    // initialize matrix
    for(int i=0;i<=n;i++)
        for(int j=0;j<=m;j++)
            H[i][j]=0;

    double start=omp_get_wtime();

    // wavefront parallelization
    for(int k=1;k<=n+m-1;k++){

#pragma omp parallel for
        for(int i=1;i<=n;i++){

            int j=k-i;
            if(j>=1 && j<=m){

                int score = (A[i-1]==B[j-1])?MATCH:MISMATCH;

                int diag = H[i-1][j-1]+score;
                int up   = H[i-1][j]+GAP;
                int left = H[i][j-1]+GAP;

                int val = diag;
                if(up>val) val=up;
                if(left>val) val=left;
                if(0>val) val=0;

                H[i][j]=val;
            }
        }
    }

    double end=omp_get_wtime();

    printf("Execution Time = %lf sec\n",end-start);
    return 0;
}
