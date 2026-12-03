//CHECK DELL'OPERATORE

#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#include "lin_alg.h"
#include "geometria.h"

//Reticolo bidimensionale, quadrato


double a = 1;//passo reticolare in ogni direzione (i check li ho fatti con m=2)
int N = 7; //numero di punti per ogni direzione del reticolo
double m = 0.1; //massa
		//
int main(){
//CHECK DELL'OPERATORE: SE LO APPLICO AD UN'ONDA PIANA, E SOTTRAGGO A CIò CHE OTTENGO L'AUTOVALORE (NOTO) PER L'ONDA PIANA STESSA, ALLORA OTTERRO' CIRCA ZERO. SE NON OTTENGO ZERO, SI PIANGE


//SONO SU RETICOLO: SOLO I MOMENTI DISCRETIZZATI OPPORTUNI SONO QUELLI CHE MI DANNO GLI AUTOVALORI VERI E PROPRI. NON POSSO SCEGLIERLI A CASO. p_mu = (2*pi/(N*a)) * n, dove n è un numero appartenente a Z
double P0 = 2*3.14/(N*a);
double P1 = P0*1;
double P2 = P0*2;
//m = 0; //TEST MINIMALE
double eigen = ((4/(a*a))*pow(sin(a*P1/2), 2) + (4/(a*a))*pow(sin(a*P2/2), 2)) + a*m*m;

double *wave = malloc(N*N*sizeof(double));
printf("Valori dell'onda nei punti del reticolo:\n");
int x, y;
for (int i=0; i<(N*N); i++){
      inv_lexi(i, N, &x, &y);	
      *(wave+i) = cos(P1*x*a + P2*y*a);
      printf("%f  ", *(wave+i)); 
     }

printf("\n Differenza tra operatore applicato all'onda piana e autovalore*onda piana: ");
double *oper_wave = malloc(N*N*sizeof(double));
oper(wave, oper_wave, N, a, m);
for (int i=0; i<(N*N); i++){
	double diff = *(oper_wave+i) - eigen*(*(wave+i));
	printf("%f  ", diff);
		}
	return 0;
}
