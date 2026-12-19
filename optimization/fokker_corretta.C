#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
////////////////////////////////////////////////
// FOKKER-PLANCK
double drift(double mu, double lambda, double x) {
        double drift = pow(mu, 2) * x - lambda * pow(x,3);
        return drift;}
int main() {
double mu_fp = 1.0;
double lam_fp = 1.0;
double D_fp = 0.15;

double xmin = -2.5;
double xmax = 2.5;
int Nx = 201;

double dx = (xmax - xmin)/(Nx-1);

double *x = (double *)malloc(Nx*sizeof(double));
double *P_x = (double *)malloc(Nx*sizeof(double));
double *P_new = (double *)malloc(Nx*sizeof(double));

for (int i = 0; i < Nx; i++) {
    x[i] = xmin + i*dx;
}

// Distribuzione iniziale gaussiana centrata in +1
double sum_P = 0.0;

for (int i = 0; i < Nx; i++) {
    P_x[i] = exp(-pow(x[i]-1.0, 2)/(2*pow(0.12,2)));
    sum_P += P_x[i];
}

// Normalizzazione: integrale di P = 1
for (int i = 0; i < Nx; i++) {
    P_x[i] = (P_x[i]/sum_P)*dx;
}

// Tempi ai quali salvare la distribuzione
const int n_times = 7;

double times[n_times] = {
    0.0, 0.5, 1.0, 5.0, 12.0, 20.0, 30.0
};

double dt = 0.0002;
double tmax = 30.0;
int Nt = (int)round(tmax/dt);

// Matrice: una riga per ogni tempo, una colonna per ogni x
double **P_x_times =
    (double **)malloc(n_times*sizeof(double *));

for (int k = 0; k < n_times; k++) {
    P_x_times[k] = (double *)malloc(Nx*sizeof(double));
}

// Salvo la distribuzione iniziale
for (int i = 0; i < Nx; i++) {
    P_x_times[0][i] = P_x[i];
}

// Indice del prossimo tempo da salvare
int next_time = 1;

// Evoluzione temporale
for (int n = 1; n <= Nt; n++) {

    // Flussi ai bordi delle celle
    double *J = (double *)malloc((Nx+1)*sizeof(double));

    // Condizioni riflettenti: flusso nullo ai bordi
    J[0] = 0.0;
    J[Nx] = 0.0;

    // Flusso sulle interfacce interne
    for (int i = 0; i < Nx-1; i++) {

        double a_left = drift(mu_fp, lam_fp, x[i]);
        double a_right = drift(mu_fp, lam_fp, x[i+1]);

        double a_face = 0.5*(a_left + a_right);
        double P_face = 0.5*(P_x[i] + P_x[i+1]);

        J[i+1] = a_face*P_face
                 - D_fp*(P_x[i+1]-P_x[i])/dx;
    }

    // Aggiornamento usando il flusso
    for (int i = 0; i < Nx; i++) {
        P_new[i] = P_x[i]
                   - dt*(J[i+1]-J[i])/dx;
    }

    // Copio il nuovo vettore nel vecchio
    for (int i = 0; i < Nx; i++) {
        P_x[i] = P_new[i];
    }

    free(J);

    // Salvo la distribuzione quando raggiungo
    // il prossimo tempo richiesto
    if (next_time < n_times &&
        n == (int)round(times[next_time]/dt)) {

        for (int i = 0; i < Nx; i++) {
            P_x_times[next_time][i] = P_x[i];
        }

        next_time++;
    }
}

// Scrittura su file: prima colonna x,
// poi una colonna per ciascun tempo
FILE *output_file = fopen("data_fokker.dat", "w");

if (output_file == NULL) {
    printf("Errore apertura file\n");
    return 1;
}

fprintf(output_file, "x P_t0 P_t01 P_t05 P_t1 P_t2 P_t5 P_t12\n");

for (int i = 0; i < Nx; i++) {

    fprintf(output_file, "%.8f", x[i]);

    for (int k = 0; k < n_times; k++) {
        fprintf(output_file, " %.10f", P_x_times[k][i]);
    }

    fprintf(output_file, "\n");
}

fclose(output_file);

// Liberazione della memoria
for (int k = 0; k < n_times; k++) {
    free(P_x_times[k]);
}

free(P_x_times);
free(x);
free(P_x);
free(P_new);
return 0;
}
