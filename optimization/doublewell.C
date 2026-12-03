#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

//LO SCOPO è MISURARE IL TEMPO DI USCITA

//potrei usare uno di quei metodi strambi per la risoluzione delle equazioni differenziali tipo runge kutta?

double delta_t;  //o dovrei metterlo come variabile delle funzioni, così da poterlo variare?
double mu;
double lambda;
double D;
int N;

void potential(double *mu, double *lambda, double *phi) {
	double potential = -((mu^2)/2) * phi^2 + lambda/4 * phi^4;
        return potential;
}

void diff_phi(double *mu, double *lambda, double *phi) {
           double delta_phi = 0;
	   double epsilon = (double) rand() / RAND_MAX; //numero random fra 0 e 1 (o deve essere fra -1 e 1?)
           double dW_t = sqrt(delta_t) * epsilon; //è il rumore 
	   delta_phi = -(-(mu^2) * phi + lambda * phi^3) * delta_t + sqrt(2*D) * dW_t;
           return delta_phi;
}


int main() {

//esempio di valori dei parametri:
mu = 1.0
lambda = 1.0
D = 0.1
delta_t = 0.01
N = 100000


double *phi = (double *)malloc(N*sizeof(double));

       for (int n = 0; n < N; n++){ 
  phi[n+1] = phi[n] + diff_phi(mu, lambda, phi[n]);
       }


free(x); //per liberare la memoria occupata da x





return 0;
}

