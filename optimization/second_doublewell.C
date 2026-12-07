#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

//LO SCOPO è MISURARE IL TEMPO DI USCITA

//potrei usare uno di quei metodi strambi per la risoluzione delle equazioni differenziali tipo runge kutta?

double delta_t;  
double mu;
double lambda;
double D;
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


double diff_phi(double mu, double lambda, double phi_n, double D) {
           double delta_phi = 0;
	  //qui genero epsilon, che ha distribuzione gaussiana con media 0 e varianza 1 (NON è UNIFORME)
	  double epsilon = gaussian_rand();

	   double dW_t = sqrt(delta_t) * epsilon; //è il rumore 
	   delta_phi = -(-pow(mu, 2) * phi_n + lambda * pow(phi_n, 3)) * delta_t + sqrt(2*D) * dW_t;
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
int dim_D = 4;
double *D_vec = (double *)malloc((dim_D)*sizeof(double)); 
for (int i = 0; i < dim_D; i++) {D_vec[i] = 0.05*(i+10);}
delta_t = 0.001; //dovrebbe essere 10^(-3) oppure 10^(-4) per assicurare stabilità
N = 1000000;
int N_traj = 20; //numero di volte in cui ricalcolo exit_time per una stessa coppia di mu e D così da poter fare la media del tempo di uscita relativo a quella coppia (la varianza del singolo exit_time è troppo grande per permettermi di fare una stima realistica con un solo valore) 
//double min1 = minimum1(mu, lambda);
//double min2 = -min1;

double *delta_V_vec = (double *)malloc(dim_mu*sizeof(double));
for (int i = 0; i < dim_mu; i++) {
	delta_V_vec[i] = pow(mu[i], 4)/(4*lambda);   //differenza tra V(0) e V_min, quindi altezza della barriera
		}


double *phi = (double *)malloc((N+1)*sizeof(double));

//questo mi serve per calcolare la media temporale di phi e vedere quando si attesta su zero, cioè quando il sistema perde memoria dello stato iniziale
double *phi_mean = (double *)malloc((N+1)*sizeof(double)); //sulla singola traiettoria
double **phi_mean_true = (double **)malloc(dim_D*sizeof(double *)); //sulle traiettorie relative alla stessa configurazione di mu e D
for (int j = 0; j < dim_D; j++) { phi_mean_true[j] = (double *)malloc((N+1)*sizeof(double));}

//double *time = (double *)malloc((100)*sizeof(double));
// Matrice per i tempi medi di uscita: exit_times[indice_mu][indice_D]
double **exit_times = (double **)malloc(dim_mu*sizeof(double *));
double **mean_exit_times = (double **)malloc(dim_mu*sizeof(double *));
for (int i = 0; i < dim_mu; i++) {
   exit_times[i] = (double *)malloc(dim_D * sizeof(double));
   mean_exit_times[i] = (double *)malloc(dim_D * sizeof(double));
   }
for (int j = 0; j < dim_mu; j++) {for (int i = 0; i < dim_D; i++) {mean_exit_times[j][i] = 0; }}

double N_traj_effettive; //numero di traiettorie in cui c'è stato davvero un passaggio della barriera

for (int j = 0; j < 1; j++) {  //provo a fissare il ciclo su mu (fisso mu al valore iniziale)
for (int i = 0; i < dim_D; i++) {
	phi_mean_true[i][0] = phi[0];
	N_traj_effettive = 0; //devo reinizializzarlo a zero per ogni coppia i,j
for (int k = 0; k < N_traj; k++) {
	exit_times[j][i] = 0; //conviene inizializzarlo a un valore impossibile per evitare che faccia cose strane nei casi in cui non c'è passaggio della barriera
	phi[0] = minimum1(mu[j], lambda); //inizializzo il campo al valore del minimo a sinistra
	phi_mean[0] = phi[0];
for (int n = 0; n < N; n++){	
   phi[n+1] = phi[n] + diff_phi(mu[j], lambda, phi[n], D_vec[i]);
   phi_mean[n+1] = (phi_mean[n]*n + phi[n+1])/(n+1);
   phi_mean_true[i][n+1] += phi_mean[n+1];
  // if (phi[n+1] > 0.0) {
	  // printf("Con D = %.3f, la barriera è stata attraversata al passo %d \n", D_vec[i], n+1);
    //       exit_times[j][i] = n+1;
//	   mean_exit_times[j][i] += exit_times[j][i];
//	   N_traj_effettive += 1;
//	   break;
//	   }
	   }}

for (int i = 0; i < dim_D; i++) {for (int n = 0; n < N; n++) {phi_mean_true[i][n] = phi_mean_true[i][n]/N_traj;}}
   /////////////////////////
 //  if (i==3 && j==1) { 
 //   phi[0] = minimum1(mu[j], lambda);
 //   for (int n = 0; n < N; n++){
 //  phi[n+1] = phi[n] + diff_phi(mu[j], lambda, phi[n], D_vec[i]);}
 //	  const char *l = "data_doublewell_trajectories.dat";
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
      //  if (N_traj_effettive > 0) {
         //   mean_exit_times[j][i] = delta_t*(mean_exit_times[j][i] / N_traj_effettive);
       // } else {
        //    mean_exit_times[j][i] = -1.0; // Valore sentinella: nessuna uscita
      //  }

}
}

 const char *l = "data_phimean.dat";
FILE *output_file_prova = fopen(l, "w");
if (output_file_prova == NULL) { // Check open
    printf("Error opening output file");
    return 1; }
fprintf(output_file_prova, "time       phi_mean[n](D=%.3f)      phi_mean[n](D=%.3f)        phi_mean[n](D=%.3f)        phi_mean[n](D=%.3f)    \n", D_vec[0], D_vec[1], D_vec[2], D_vec[3]);
for (int q = 0; q < N; q++) {
         fprintf(output_file_prova, "%.3f        %.5f        %.5f         %.5f         %.5f\n", q*delta_t, phi_mean_true[0][q],  phi_mean_true[1][q],  phi_mean_true[2][q],  phi_mean_true[3][q]);
   }


free(phi); //per liberare la memoria occupata da phi
free(mu);
free(D_vec);

//ho delle matrici quindi devo liberare prima le righe interne
for (int i = 0; i < dim_mu; i++) {
    free(exit_times[i]);
    free(mean_exit_times[i]);
}
for (int i = 0; i < dim_D; i++) {
	free(phi_mean_true[i]);}
//solo dopo posso liberare l'array principale
free(phi_mean_true);
free(exit_times);
free(mean_exit_times);
free(phi_mean);
free(delta_V_vec);

return 0;
}

