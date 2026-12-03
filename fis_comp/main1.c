//MAIN1.C: PRIMA PROVA DI SOLVER 

#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <complex.h> //libreria che mi dà i numeri complessi e quindi anche l'esponenziale complesso che mi serve per fare il check con l'onda piana

#include "lin_alg.h"
#include "geometria.h"

//Reticolo bidimensionale, quadrato


double a = 1; //passo reticolare in ogni direzione (i check li ho fatti con m=2)
int N = 7; //numero di punti per ogni direzione del reticolo
double m = 0.1; //massa 
int main(){
double **vec = (double**)malloc(N*sizeof(double*));
for (int i=0; i<N; i++){
	vec[i] = (double*)malloc(N*sizeof(double));
       }
double *phi = (double*)malloc(N*N*sizeof(double));

for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
    //*(*(vec+i)+j) = (double) rand() / RAND_MAX;
    *(*(vec+i)+j) = rand() % (10000 + 1); //così inizializzo il vettore con numeri random compresi fra 0 e 10000
    *(phi+lexi(i, j, N)) = *(*(vec+i)+j); //questa dovrebbe essere la conversione da matrice a vettore(spero)
    printf("Cartesiane: %d, %d; lessicografico: %d; valore: %f\n",i, j, lexi(i,j,N), *(*(vec+i)+j)); }}

double *v = sec_der(phi, N, a);
printf("%f\n", *(v));

int *delta = delta_K(phi, N);
for (int i=0; i<(N*N); i++){
	printf("%f, %d\n", *(phi+i), *(delta+i));
}

//DEVO TROVARE IL CODICE PER L'INVERSIONE DI UNA MATRICE SPARSA PER FARE L'INVERSA E CONTROLLARE CHE EFFETTIVAMENTE LA DELTA DI KRONECKER PER L'INVERSO DELL'OPERATORE MI DA' IL CAMPO DI PARTENZA? CHE DEVO FARE ESATTAMENTE A QUESTO PUNTO?
//IL CAMPO VA INIZIALIZZATO CON VALORI RANDOM, GIUSTO? QUI SONO COMPRESI TRA 0 E 1, MA IN TEORIA POSSO ESTENEDERE QUESTO RANGE (ANCHE A NUMERI NEGATIVI, NO?), GIUSTO?
//
//
//
//INIZIALIZZO IL CAMPO PHI CON VALORI RANDOM COMPRESI TRA 0 E 1 (GIA' FATTO SOPRA)
// applico l'operatore finché non raggiungo qualcosa di sufficientemente simile alla delta di kronecker (devo quindi impostare una tolleranza)  RINONIMO QUI PHI FACENDOLO DIVENTARE BETA COSì DA USARE PHI PER IL SOLVER CHE USA IL CONJUGATE GRADIENT
double *beta = phi; 
for (int k=0; k<4; k++){
	double *vec = malloc(N*N*sizeof(double));
	for (int i=0; i<(N*N); i++){
            //vec[i] = sec_der(phi, N, a)[i] + (a*m*m)*phi[i];
	    *(vec+i) = *(oper(beta, N, a, m)+i);
			   }
    beta = vec;
    free(vec);
    }

for (int i=0; i<(N*N); i++){
	double diff;
        diff = *(beta+i)-(*(delta+i));
        printf("%f  ", diff);
        }

//QUI SCRIVO IL SOLVER IN TERMINI DI CONJUGATE GRADIENT: AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
//double tolerance = pow(10, -6);
//la mia delta di kronecker è il puntatore a un vettore di interi "delta"



//CHECK DEL SOLVER: SE LO APPLICO AD UN'ONDA PIANA, E SOTTRAGGO A CIò CHE OTTENGO L'AUTOVALORE (NOTO) PER L'ONDA PIANA STESSA, ALLORA OTTERRO' CIRCA ZERO. SE NON OTTENGO ZERO, SI PIANGE

double p1 = 2.3;
double p2 = 3.4;
double eigen = ((2/a)*sin(a*p1/2) + (2/a)*sin(a*p2/2)) + a*m*m;
double *wave = malloc(N*N*sizeof(double));

for (int i=0; i<(N*N); i++){
      double x1 = *(inv_lexi(i, N)) * a;
      double x2 = *(inv_lexi(i, N)+1) * a;
      *(wave+i) = cos(p1*x1 + p2*x2);
      printf("%f  ", *(wave+i));
          }
printf("Differenza tra operatore applicato all'onda piana e autovalore*onda piana: ");
for (int i=0; i<(N*N); i++){
	double diff = *(oper(wave, N, a, m)+i) - eigen*(*(wave+i));
	printf("%f  ", diff);
}

    return 0;
}

  

