#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

//LO SCOPO è MISURARE IL TEMPO DI USCITA

//potrei usare uno di quei metodi strambi per la risoluzione delle equazioni differenziali tipo runge kutta?

double delta_t;  
double mu;
double lambda;
double D0;
double D2;
int N;

double potential(double mu, double lambda, double phi_n) {
	double potential = -(pow(mu, 2)/2.) * pow(phi_n, 2) + lambda/4. * pow(phi_n, 4);
        return potential;
}

//il generatore di numeri casuali va inizializzato fuori da cicli e funzioni perché altrimenti fa bordello
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
// Generatore di numeri gaussiani (Media 0, Varianza 1) in C
// Usa la trasformata di Box-Muller
double gaussian_rand() {
    double u1 = (double)rand() / RAND_MAX;
    double u2 = (double)rand() / RAND_MAX;
    // Evita log(0)
    while (u1 == 0.0) u1 = (double)rand() / RAND_MAX; 
    return sqrt(-2.0 * log(u1)) * cos(2.0 * M_PI * u2);
}


//qui metto le funzioni per calcolare i due minimi simmetrici, che chiamo min1 e min2
double minimum1(double mu, double lambda) {
	double min1 = -sqrt(pow(mu, 2)/lambda);
	return min1; }


double diff_phi(double mu, double lambda, double phi_n, double D0, double D2) {
           double delta_phi = 0;
	  //qui genero epsilon, che ha distribuzione gaussiana con media 0 e varianza 1 (NON è UNIFORME)
	  double epsilon = gaussian_rand();

	   double dW_t = sqrt(delta_t) * epsilon; //è il rumore 
	   delta_phi = -(-pow(mu, 2) * phi_n + lambda * pow(phi_n, 3)) * delta_t + sqrt(2*(D0+D2*phi_n)) * dW_t;
           return delta_phi;
}


int main() {
// Inizializza il generatore di numeri casuali UNA SOLA VOLTA
    srand((unsigned int)time(NULL));

//esempio di valori dei parametri:
int dim_mu = 4;
double *mu = (double *)malloc((dim_mu)*sizeof(double));
for (int i = 0; i < dim_mu; i++) {mu[i] = 0.1*(i+15);}
lambda = 1.0;
D0 = 1;
//int dim_D0 = 1;
//double *D0_vec = (double *)malloc((dim_D0)*sizeof(double)); 
//for (int i = 0; i < dim_D0; i++) {D0_vec[i] = 0.1*(i+10);} //era 0.05 anziché 0.3
//D2 = 0.3; ////////////////////////////////////////////////////////////////////////////////////////////////
int dim_D2 = 3;
double *D2_vec = (double *)malloc((dim_D2)*sizeof(double));
for (int i = 0; i < dim_D2; i++) {D2_vec[i] = 0.3*(0.1*i+1);}
delta_t = 0.001; //dovrebbe essere 10^(-3) oppure 10^(-4) per assicurare stabilità
N = 1000000;
int N_traj = 400; //numero di volte in cui ricalcolo exit_time per una stessa coppia di mu e D così da poter fare la media del tempo di uscita relativo a quella coppia (la varianza del singolo exit_time è troppo grande per permettermi di fare una stima realistica con un solo valore) 
//double min1 = minimum1(mu, lambda);
//double min2 = -min1;

double *delta_V_vec = (double *)malloc(dim_mu*sizeof(double));
for (int i = 0; i < dim_mu; i++) {
	delta_V_vec[i] = pow(mu[i], 4)/(4*lambda);   //differenza tra V(0) e V_min, quindi altezza della barriera
		}


double *phi = (double *)malloc((N+1)*sizeof(double));

//double *time = (double *)malloc((100)*sizeof(double));
// Matrice per i tempi medi di uscita: exit_times[indice_mu][indice_D]
double **exit_times = (double **)malloc(dim_mu*sizeof(double *));
double **mean_exit_times = (double **)malloc(dim_mu*sizeof(double *));
for (int i = 0; i < dim_mu; i++) {
   exit_times[i] = (double *)malloc(dim_D2 * sizeof(double));
   mean_exit_times[i] = (double *)malloc(dim_D2 * sizeof(double));
   }
for (int j = 0; j < dim_mu; j++) {for (int i = 0; i < dim_D2; i++) {mean_exit_times[j][i] = 0; }}

double N_traj_effettive; //numero di traiettorie in cui c'è stato davvero un passaggio della barriera

for (int j = 0; j < dim_mu; j++) {
for (int i = 0; i < dim_D2; i++) {
	N_traj_effettive = 0; //devo reinizializzarlo a zero per ogni coppia i,j
for (int k = 0; k < N_traj; k++) {
	exit_times[j][i] = 0; //conviene inizializzarlo a un valore impossibile per evitare che faccia cose strane nei casi in cui non c'è passaggio della barriera
	phi[0] = minimum1(mu[j], lambda); //inizializzo il campo al valore del minimo a sinistra
for (int n = 0; n < N; n++){	
   phi[n+1] = phi[n] + diff_phi(mu[j], lambda, phi[n], D0, D2_vec[i]);
   if (phi[n+1] > 0.0) {
	  // printf("Con D0 = %.3f, la barriera è stata attraversata al passo %d \n", D0_vec[i], n+1);
           exit_times[j][i] = n+1;
	   mean_exit_times[j][i] += exit_times[j][i];
	   N_traj_effettive += 1;
	   break;}}}
   /////////////////////////
  // if (i==3 && j==1) { 
   // phi[0] = minimum1(mu[j], lambda);
   // for (int n = 0; n < N; n++){
  // phi[n+1] = phi[n] + diff_phi(mu[j], lambda, phi[n], D0_vec[i]);}}
	 // const char *l = "data_doublewell_bothwells.dat";
//qui provo a fare il file di output, su cui stampo solo l'ultimo phi prodotto (cioè con l'ultimo valore di D)
//FILE *output_file_prova = fopen(l, "w");
//if (output_file_prova == NULL) { // Check open
  //  printf("Error opening output file");
   // return 1; }
//fprintf(output_file_prova, "n      phi\n");
//for (int q = 0; q < N; q++) {  
  //       fprintf(output_file_prova, "%d      %.5f      \n", q, phi[q]);
  // }
//}
///////////////////////
     
  //}}

// Calcola la media SOLO se c'è stata almeno un'uscita
        if (N_traj_effettive > 0) {
            mean_exit_times[j][i] = delta_t*(mean_exit_times[j][i] / N_traj_effettive);
        } else {
            mean_exit_times[j][i] = -1.0; // Valore sentinella: nessuna uscita
        }

}
}


const char *b = "data_noise_x.dat";
//qui provo a fare il file di output, su cui stampo solo l'ultimo phi prodotto (cioè con l'ultimo valore di D)
FILE *output_file = fopen(b, "w");
if (output_file == NULL) { // Check open
    printf("Error opening output file");
    return 1;
  }  //serve per il debugging
 // Write the results to the output file
  fprintf(output_file, "n      phi\n");
  for (int j = 0; j < 500000; j++) {  //senza che ci metto tutti gli N eventi, ne bastano 10000 per vedere se fa quello che deve fare
         fprintf(output_file, "%d      %.5f      \n", j, phi[j]);
   }
 
fclose(output_file);

const char *c = "data_noise_x_exittime.dat";
//qui provo a fare il file di output, su cui stampo solo l'ultimo phi prodotto (cioè con l'ultimo valore di D)
FILE *output_file_time = fopen(c, "w");
if (output_file_time == NULL) { // Check open
    printf("Error opening output file");
    return 1;
  }  //serve per il debugging
 // Write the results to the output file
  fprintf(output_file_time, " DeltaV/D          exit time  \n");
  for (int j = 0; j < dim_mu; j++) {
  for (int i = 0; i < dim_D2; i++) {
	  // Stampa SOLO se la media è valida (maggiore di zero)
        if (mean_exit_times[j][i] > 0.0) {
         fprintf(output_file_time, "%.2f            %.5f      \n", delta_V_vec[j]/D0, mean_exit_times[j][i]);
   }}}

fclose(output_file_time);

free(phi); //per liberare la memoria occupata da phi
free(mu);
//free(D0_vec);
free(D2_vec);

//ho delle matrici quindi devo liberare prima le righe interne
for (int i = 0; i < dim_mu; i++) {
    free(exit_times[i]);
    free(mean_exit_times[i]);
}
//solo dopo posso liberare l'array principale
free(exit_times);
free(mean_exit_times);

free(delta_V_vec);

return 0;
}

