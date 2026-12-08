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

//# Drift: a(x) = -V'(x)
//a = mu**2 * x - lam * x**3
double drift(double mu, double lambda, double x) {
	double drift = pow(mu, 2) * x - lambda * pow(x,3);
	return drift;}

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
   exit_times[i] = (double *)malloc(dim_D * sizeof(double));
   mean_exit_times[i] = (double *)malloc(dim_D * sizeof(double));
   }
for (int j = 0; j < dim_mu; j++) {for (int i = 0; i < dim_D; i++) {mean_exit_times[j][i] = 0; }}

double N_traj_effettive; //numero di traiettorie in cui c'è stato davvero un passaggio della barriera


////////////////////////////////////////////////
//FOKKER-PLANCK

const char *a = "data_fokker.dat";
//qui provo a fare il file di output, su cui stampo solo l'ultimo phi prodotto (cioè con l'ultimo valore di D)
FILE *output_file = fopen(a, "w");
if (output_file == NULL) { // Check open
    printf("Error opening output file");
    return 1;
  }  //serve per il debugging
 // Write the results to the output file
  fprintf(output_file, " t0      t1       t2       t3      t4       t5        t6     \n");

double mu_fp = 1.0;
double lam_fp = 1.0;
double D_fp = 0.15;
//Reticolo spaziale
double xmin = -2.5;
double xmax = 2.5;
int Nx = 201; //numero di punti sull'asse x
double *x = (double *)malloc(Nx*sizeof(double));
x[0] = xmin;
double dx = (xmax-xmin)/Nx;
for (int i = 0; i < Nx; i++) {
	x[i] += dx;}
//Reticolo temporale
double dt = 0.0002;
double tmax = 12.0;
int Nt = int(tmax/dt);
//vettore probabilità
double *P_x = (double *)malloc(Nx*sizeof(double));
double sum_P = 0;
for (int i = 0; i < Nx; i++) {P_x[i] = exp(-pow((x[i]-1), 2)/(2*pow(0.12,2))); //la distribuzione iniziale è una gaussiana molto piccata (ha varianza 0.12 che è pochino) centrata su 1
                              sum_P += P_x[i];}
for (int i = 0; i < Nx; i++) {P_x[i] / sum_P;} //così ho una distribuzione iniziale normalizzata a 1
double *times = (double *)malloc(7*sizeof(double));
times[0] = 0; times[1] = 0.1; times[2] = 0.5; times[3] = 1; times[4] = 2; times[5] = 5; times[6] = 12; //= {0, 0.1, 0.5, 1, 2, 5, 12}; 
//sono gli unici tempi che trascriverò effettivamente su file
double **P_x_times = (double **)malloc(7*sizeof(double *));                                                  
for (int i = 0; i < 7; i++) {                                                                                         
P_x_times[i] = (double *)malloc(Nx * sizeof(double)); }                                                                
for (int j = 0; j < 7; j++) {for (int i = 0; i < Nx; i++) {P_x_times[j][i] = 0; }} 
for (int j = 0; j < Nt; j++) {
     for (int i = 0; i < Nx; i++) {
              P_x[i] = P_x[i] + dt * ((drift(mu_fp, lam_fp, x[i+1])*P_x[i+1] - drift(mu_fp, lam_fp, x[i-1])*P_x[i-1])/(2*dx) + D_fp * (P_x[i+1] - 2*P_x[i] + P_x[i-1])/(dx*dx)); 
	     for (int k = 0; k < 7; k++) {
	      if (((Nt*dt)-times[k]) < 0.00001) {           
	      P_x_times[k][i] = P_x[i];
   }}
}}
for (int k = 0; k < 7; k++) {for (int i = 0; i < Nx; i++) {
fprintf(output_file, "%.5f       %.5f      %.5f      %.5f      %.5f      %.5f      %.5f   \n", P_x_times[0][i], P_x_times[1][i], P_x_times[2][i], P_x_times[3][i], P_x_times[4][i], P_x_times[5][i], P_x_times[6][i]);}}
fclose(output_file);

free(phi); //per liberare la memoria occupata da phi
free(mu);
free(D_vec);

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

