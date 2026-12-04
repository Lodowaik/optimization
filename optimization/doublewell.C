#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include <random>

//LO SCOPO è MISURARE IL TEMPO DI USCITA

//potrei usare uno di quei metodi strambi per la risoluzione delle equazioni differenziali tipo runge kutta?

double delta_t;  //o dovrei metterlo come variabile delle funzioni, così da poterlo variare?
double mu;
double lambda;
double D;
int N;

double potential(double mu, double lambda, double phi_n) {
	double potential = -(pow(mu, 2)/2.) * pow(phi_n, 2) + lambda/4. * pow(phi_n, 4);
        return potential;
}

double diff_phi(double mu, double lambda, double phi_n) {
           double delta_phi = 0;
	  // double epsilon = (double) rand() / RAND_MAX; //numero random fra 0 e 1 (o deve essere fra -1 e 1?)
           
	  //qui genero epsilon, che ha distribuzione gaussiana con media 0 e varianza 1 (NON è UNIFORME) 
          std::mt19937 generator;
          double mean = 0.0;
          double stddev  = 1.0;
          std::normal_distribution<double> normal(mean, stddev);
	  double epsilon = normal(generator);

	   double dW_t = sqrt(delta_t) * epsilon; //è il rumore 
	   delta_phi = -(-pow(mu, 2) * phi_n + lambda * pow(phi_n, 3)) * delta_t + sqrt(2*D) * dW_t;
           return delta_phi;
}


int main() {

//esempio di valori dei parametri:
mu = 1.0;
lambda = 1.0;
D = 0.1;
delta_t = 0.01;
N = 100000;


double *phi = (double *)malloc(N*sizeof(double));

for (int n = 0; n < N; n++){ 
   phi[n+1] = phi[n] + diff_phi(mu, lambda, phi[n]);
   }

const char *b = "data_doublewell.dat";
//qui provo a fare il file di output
FILE *output_file = fopen(b, "w");
if (output_file == NULL) { // Check open
    printf("Error opening output file");
    return 1;
  }  //serve per il debugging
 // Write the results to the output file
  fprintf(output_file, "n      phi\n");
  for (int j = 0; j < N; j++) {
         fprintf(output_file, "%d      %.5f      \n", j, phi[j]);
   }
 
fclose(output_file);

free(phi); //per liberare la memoria occupata da phi

return 0;
}

