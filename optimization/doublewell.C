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

//il generatore di numeri casuali va inizializzato fuori da cicli e funzioni perché altrimenti fa bordello
 std::mt19937 generator;
 double mean = 0.0;
 double stddev  = 1.0;
 std::normal_distribution<double> normal(mean, stddev);

//qui metto le funzioni per calcolare i due minimi simmetrici, che chiamo min1 e min2
double minimum1(double mu, double lambda) {
	double min1 = -sqrt(pow(mu, 2)/lambda);
	return min1; }


double diff_phi(double mu, double lambda, double phi_n, double D) {
           double delta_phi = 0;
	  // double epsilon = (double) rand() / RAND_MAX; //numero random fra 0 e 1 (o deve essere fra -1 e 1?)
           
	  //qui genero epsilon, che ha distribuzione gaussiana con media 0 e varianza 1 (NON è UNIFORME)
	  double epsilon = normal(generator);

	   double dW_t = sqrt(delta_t) * epsilon; //è il rumore 
	   delta_phi = -(-pow(mu, 2) * phi_n + lambda * pow(phi_n, 3)) * delta_t + sqrt(2*D) * dW_t;
           return delta_phi;
}


int main() {

//esempio di valori dei parametri:
double *mu = (double *)malloc((10)*sizeof(double));
for (int i = 0; i < 10; i++) {mu[i] = 0.1*(i+1);}
lambda = 1.0;
double *D_vec = (double *)malloc((10)*sizeof(double)); 
for (int i = 0; i < 10; i++) {D_vec[i] = 0.008*(i+1);}
delta_t = 0.01;
N = 100000;
//double min1 = minimum1(mu, lambda);
//double min2 = -min1;

double *delta_V_vec = (double *)malloc(10*sizeof(double));
for (int i = 0; i < 10; i++) {
	delta_V_vec[i] = pow(mu[i], 4)/(4*lambda);   //differenza tra V(0) e V_min, quindi altezza della barriera
		}


double *phi = (double *)malloc((N+1)*sizeof(double));
//phi[0] = min1; //inizializzo il campo al valore del minimo a sinistra

double *time = (double *)malloc((100)*sizeof(double));

for (int j = 0; j < 10; j++) {
for (int i = 0; i < 10; i++) {
	phi[0] = minimum1(mu[j], lambda);
for (int n = 0; n < N; n++){	
   phi[n+1] = phi[n] + diff_phi(mu[j], lambda, phi[n], D_vec[i]);
   if (phi[n] > 0.0) {
	   printf("Con D = %.3f, la barriera è stata attraversata al passo %d \n", D_vec[i], n);
           time[(j+1)*i] = n;
	   break;}
     }   
   }
}


const char *b = "data_doublewell.dat";
//qui provo a fare il file di output, su cui stampo solo l'ultimo phi prodotto (cioè con l'ultimo valore di D)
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

const char *c = "data_doublewell_exittime.dat";
//qui provo a fare il file di output, su cui stampo solo l'ultimo phi prodotto (cioè con l'ultimo valore di D)
FILE *output_file_time = fopen(c, "w");
if (output_file_time == NULL) { // Check open
    printf("Error opening output file");
    return 1;
  }  //serve per il debugging
 // Write the results to the output file
  fprintf(output_file_time, " DeltaV/D          exit time  \n");
  for (int j = 0; j < 10; j++) {
  for (int i = 0; i < 10; i++) {
         fprintf(output_file_time, "%.2f            %.5f      \n", delta_V_vec[i]/D_vec[j], time[(i+1)*j]);
   }}

fclose(output_file_time);




free(phi); //per liberare la memoria occupata da phi

return 0;
}

