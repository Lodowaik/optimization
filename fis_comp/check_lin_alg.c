//CHECK_LIN_ALG.C

#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#include "lin_alg.h"
#include "geometria.h"
//DEVO INCLUDERE ANCHE LA LIBRERIA GEOMETRIA? NO, GIUSTO? è COMPLICATO FAR PARLARE DUE LIBRERIE, DICO BENE? PROVO A FARLE INDIPENDENTI, ANCHE PER EVITARE ERRORI CONCATENATI
//
//Qui devo implementare le funzioni alla base dell'algebra lineare che mi serve per questo problema.
//
//Reticolo bidimensionale, quadrato


double a = 2;
int N = 5;

int main(){
double **vec = (double**)malloc(N*sizeof(double*));
//vec = (double**)malloc(N*sizeof(double*));
for (int i=0; i<N; i++){
	vec[i] = (double*)malloc(N*sizeof(double));
       }
double *phi = (double*)malloc(N*N*sizeof(double));
//phi = (double*)malloc(N*N*sizeof(double);


for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
    *(*(vec+i)+j) = i+j;
   // printf("%d, %d: %f\n",i, j, *(*(vec+i)+j));
    *(phi+lexi(i, j, N)) = *(*(vec+i)+j); //questa dovrebbe essere la conversione da matrice a vettore(spero)
   printf("Cartesiane: %d, %d; lessicografico: %d; valore: %f\n",i, j, lexi(i,j,N), *(*(vec+i)+j)); }}

double *v = sec_der(phi, N, a);
printf("%f\n", *(v));

//ORA CHECKO LA DELTA DI KRONEKER
//int *delta_K(double *phi, int N)
int *delta = delta_K(phi, N);
for (int i=0; i<(N*N); i++){
	printf("%d\n", *(delta+i));
}


    return 0;
}

  

