#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void autocorrelation(double *dx, int N, int maxlag) {
    double mean = 0.0, var = 0.0;

    // media
    for (int i = 0; i < N; i++) mean += dx[i];
    mean /= N;

    // varianza
    for (int i = 0; i < N; i++) var += (dx[i] - mean) * (dx[i] - mean);
    
    printf("Lag\tACF\n");
    for (int lag = 0; lag <= maxlag; lag++) {
        double num = 0.0;
        for (int i = 0; i < N - lag; i++) {
            num += (dx[i] - mean) * (dx[i + lag] - mean);
        }
        double Ck = num / var;
        printf("%d\t%.6f\n", lag, Ck);
    }
}
int main() {
    int N = 10000;
    double *dx =(double*) malloc(N * sizeof(double));
   int nsteps = 200;
   int ntraj = 200;
    for (int j = 0; j < ntraj; j++){   
    for (int i = 0; i < nsteps; i++){
   double r;
   r = (double) rand() / RAND_MAX;
   if (-0.0001<=r<0.50){
            dx[j*nsteps+i] = 1; }  
   else {
            dx[j*nsteps+i] = -1; }    }
		    }

    autocorrelation(dx, N, 5);  // calcola ACF fino a lag=50

    free(dx);
    return 0;
}

