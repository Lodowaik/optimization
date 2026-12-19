#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

//QUI MISURO LA CONVREGENZA DI TAU AL VARIARE DEL PASSO DI INTEGRAZIONE DT 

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


double diff_phi(double mu, double lambda, double phi_n, double D, double delta_t) {
           double delta_phi = 0;
	  //qui genero epsilon, che ha distribuzione gaussiana con media 0 e varianza 1 (NON è UNIFORME)
	  double epsilon = gaussian_rand();

	   double dW_t = sqrt(delta_t) * epsilon; //è il rumore 
	   delta_phi = -(-pow(mu, 2) * phi_n + lambda * pow(phi_n, 3)) * delta_t + sqrt(2*D) * dW_t;
           return delta_phi;
}


double fit_tau_exp(double *corr, int N, double dt,
                   int n_min, int n_max) {

    double Sx = 0.0;
    double Sy = 0.0;
    double Sxx = 0.0;
    double Sxy = 0.0;
    int count = 0;

    for (int n = n_min; n <= n_max; n++) {

        double t = n * dt;
        double C = corr[n];
        // Il logaritmo richiede C strettamente positivo
        if (C <= 0.0)
            continue;
        double y = log(C);
        Sx  += t;
        Sy  += y;
        Sxx += t * t;
        Sxy += t * y;
        count++;
    }

    if (count < 2)
        return -1.0;

    // Coefficiente angolare della retta
    double b = (count * Sxy - Sx * Sy) /
               (count * Sxx - Sx * Sx);

    if (b >= 0.0)
        return -1.0;

    double tau = -1.0 / b;

    return tau;
}


int main() {
// Inizializza il generatore di numeri casuali UNA SOLA VOLTA
    srand((unsigned int)time(NULL));

//esempio di valori dei parametri:
double mu = 1.5;
lambda = 1;
double D_tau = 0.3;
//int iter = 100;
//delta_t = 0.001; //dovrebbe essere 10^(-3) oppure 10^(-4) per assicurare stabilità
int dim_dt = 7;
double *dt = (double *)malloc((dim_dt)*sizeof(double));
dt[0] = 0.01;
dt[1] = 0.0085;
dt[2] = 0.007;
dt[3] = 0.005;
dt[4] = 0.0025;
dt[5] = 0.001;
dt[6] = 0.0005;
double tau_vec[dim_dt];
int *N = (int *)malloc(dim_dt*sizeof(int));
N[0] = 2000000;
for (int i = 1; i < dim_dt; i++) {N[i] = int(N[0]*dt[0]/dt[i]);}
int N_traj = 200; //numero di volte in cui ricalcolo exit_time per una stessa coppia di mu e D così da poter fare la media del tempo di uscita relativo a quella coppia (la varianza del singolo exit_time è troppo grande per permettermi di fare una stima realistica con un solo valore) 
//double min1 = minimum1(mu, lambda);
//double min2 = -min1;

double	delta_V_vec = pow(mu, 4)/(4*lambda);   //differenza tra V(0) e V_min, quindi altezza della barriera
		
//double *phi = (double *)malloc((N+1)*sizeof(double));

//questo mi serve per calcolare la media temporale di phi e vedere quando si attesta su zero, cioè quando il sistema perde memoria dello stato iniziale
//double *phi_mean = (double *)malloc((N+1)*sizeof(double)); //sulla singola traiettoria
double **phi_mean_true = (double **)malloc(dim_dt*sizeof(double *)); //sulle traiettorie relative alla stessa configurazione di mu e D
for (int j = 0; j < dim_dt; j++) { phi_mean_true[j] = (double *)malloc((N[j]+1)*sizeof(double));
for (int n = 0; n < N[j]; n++) {phi_mean_true[j][n] = 0; }}
int N_big = 50000;
double *phi_big = (double *)malloc((N_big+1)*sizeof(double)); //qui metto il valore di phi per una traiettoria lunghissima che mi serve per ottenere il grafico di cofnronto tra distribuzione teorica e distribuzione che si ottiene dalla simulazione
//double *time = (double *)malloc((100)*sizeof(double));
// Matrice per i tempi medi di uscita: exit_times[indice_mu][indice_D]
//double **exit_times = (double **)malloc(dim_mu*sizeof(double *));
//double **mean_exit_times = (double **)malloc(dim_mu*sizeof(double *));
//for (int i = 0; i < dim_mu; i++) {
   //exit_times[i] = (double *)malloc(iter * sizeof(double));
   //mean_exit_times[i] = (double *)malloc(iter * sizeof(double));
   //}
//for (int j = 0; j < dim_mu; j++) {for (int i = 0; i < iter; i++) {mean_exit_times[j][i] = 0; }}

double N_traj_effettive; //numero di traiettorie in cui c'è stato davvero un passaggio della barriera

for (int i = 0; i < dim_dt; i++) {
	double *phi = (double *)malloc((N[i]+1)*sizeof(double));
	double *phi_mean = (double *)malloc((N[i]+1)*sizeof(double)); //sulla singola traiettoria
	phi_mean_true[i][0] += phi[0];
	N_traj_effettive = 0; //devo reinizializzarlo a zero per ogni coppia i,j
for (int k = 0; k < N_traj; k++) {
//	exit_times[j][i] = 0; //conviene inizializzarlo a un valore impossibile per evitare che faccia cose strane nei casi in cui non c'è passaggio della barriera
	phi[0] = minimum1(mu, lambda); //inizializzo il campo al valore del minimo a sinistra
	phi_mean[0] = phi[0];
	phi_mean_true[i][0] += phi[0];
for (int n = 0; n < N[i]; n++){	
//   phi[n+1] = phi[n] + diff_phi(mu[j], lambda, phi[n], D_vec[i]);
  // phi_mean[n+1] = (phi_mean[n]*n + phi[n+1])/(n+1);
  // phi_mean_true[i][n+1] += phi_mean[n+1];
  // if (phi[n+1] > 0.0) {
	  // printf("Con D = %.3f, la barriera è stata attraversata al passo %d \n", D_vec[i], n+1);
    //       exit_times[j][i] = n+1;
//	   mean_exit_times[j][i] += exit_times[j][i];
//	   N_traj_effettive += 1;
//	   break;
//	   }
	   }}}

for (int i = 0; i < dim_dt; i++) {for (int n = 0; n < N[i]; n++) {phi_mean_true[i][n] = phi_mean_true[i][n]/N_traj;}}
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
      //  }}}
//////////////////////////////////////////////////////////////////////////////////////////////////////////
// Fisso mu al primo valore del vettore (così la barriera è più bassa e si arriva prima alla condizione in cui il sistema si dimentica delle condizioni iniziali)
int j = 0;
//double D_tau = D_vec[0];
//int iter = 50;
/////////////////////////////////////////////////////////////////////////////
///qui calcolo l'autocorrelazione di s per vedere in che modo il tempo di "perdita di memoria" è calcolabile con un fit esponenziale dell'autocorrelazione di s
double **sign = (double **)malloc(dim_dt*sizeof(double *));
double **corr = (double **)malloc(dim_dt*sizeof(double *));
		for (int i = 0; i < dim_dt; i++) {
		sign[i] = (double *)malloc((N[i]+1)*sizeof(double));
		corr[i] = (double *)malloc((N[i]+1)*sizeof(double));}
                



for (int i = 0; i < dim_dt; i++) {
     double *phi = (double *)malloc((N[i]+1)*sizeof(double));                                                                double *phi_mean = (double *)malloc((N[i]+1)*sizeof(double)); //sulla singola traiettoria  
    // Azzero la media d'insieme per questa iterazione
    for (int n = 0; n <= N[i]; n++) {
            corr[i][n] = 0.0;
	    phi_mean_true[i][n] = 0.0;
    }

    // Ripeto la simulazione N_traj volte
    for (int k = 0; k < N_traj; k++) {

        // Condizione iniziale: minimo sinistro
        phi[0] = minimum1(mu, lambda);
        phi_mean[0] = phi[0];
        // Accumulo anche il valore iniziale
        phi_mean_true[i][0] += phi[0];
        sign[i][0] = -1;
	corr[i][0] += 1;
        // Evoluzione stocastica
        for (int n = 0; n < N[i]; n++) {
            
            phi[n+1] = phi[n] +
                diff_phi(mu, lambda, phi[n], D_tau, dt[i]);
               if (phi[n+1]<0){sign[i][n+1]=-1;}
	       if (phi[n+1]>=0){sign[i][n+1]=1;}
	       corr[i][n+1] += sign[i][0]*sign[i][n+1]; 
///provo a  mettere anche phi_mean:
phi_mean[n+1] = (phi_mean[n]*n + phi[n+1])/(n+1);

            // Accumulo il valore di phi al tempo t_n
            phi_mean_true[i][n+1] += phi_mean[n+1];   //secondo chat qui ci va phi[n+1]
        }
    }

    // Calcolo la media sulle traiettorie
    for (int n = 0; n <= N[i]; n++) {
        phi_mean_true[i][n] /= N_traj;
	corr[i][n] /= N_traj;
    }
    tau_vec[i] = fit_tau_exp(corr[i], N[i], dt[i],
                         1000, 80000);
}

//double D_big = 2; //metto D grande per la simulazione che mi serve per confrontare distribuzione teorica e sperinentale: così arriva prima all'equilibrio                                                                                     
//	phi_big[0] = minimum1(mu[j], lambda); //inizializzo il campo al valore del minimo a sinistra                 
//	for (int n = 0; n < N_big; n++){                                                                                            phi_big[n+1] = phi_big[n] + diff_phi(mu[j], lambda, phi_big[n], D_big); }

	  
///////////////////////////////////////////////////////////////////////////////////////////////////77


const char *k = "data_tau_convergenza.dat";
//CONTINUARE SCRIVENDO COME DATA.PHIMEAN L'OUTPUT
//DALLA CORRELAZIONE SI PUò STIMARE IL TEMPO DI PERDITA DI MEMORIA	
FILE *output_file_tau = fopen(k, "w");
if (output_file_tau ==NULL) {
	printf("Error opening output file");
	return 1;}
fprintf(output_file_tau, "dt     tau   \n");
for (int j = 0; j < dim_dt; j++) {
	fprintf(output_file_tau, "%.5f   %.5f \n", dt[j], tau_vec[j]);} 
fclose(output_file_tau);


//free(phi); //per liberare la memoria occupata da phi
free(phi_big);
//ho delle matrici quindi devo liberare prima le righe interne

for (int i = 0; i < dim_dt; i++) {
	free(phi_mean_true[i]);
         free(sign[i]);
         free(corr[i]);}
//solo dopo posso liberare l'array principale
free(phi_mean_true);
//free(phi_mean);
free(sign);
free(corr);

return 0;
}

