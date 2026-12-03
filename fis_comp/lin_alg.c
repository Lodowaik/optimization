//LIN_ALG.C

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
//questo file dovrà essere una LIBRERIA

//double *f_der(int n, int m, double a, int mu){
 // double der_phi;der_phi = 0;}  //serve effettivamente che mi definisca le singole derivate forward e backward?

double *b_der(double *phi, double a, int mu); //derivata in avanti (backward derivative):
					      //sarà (phi(x)-phi(x-a))/a, dove phi è un vettore, x è un certo a*n (con n intero),
					      //a è il passo reticolare e mu la direzione su cui mi sposto
					      //(orizzontale o verticale, dato che il mio reticolo è bidimensionale)




//HA SENSO DEFINIRLA NELLO SPAZIO CARTESIANO CIOE COME FUNZIONE DI UNA CERTA DIREZIONE MU? QUI L'HO DEFINITA DIRETTAMENTE COME FUNZIONE DEL SOLO INDICE LESSICOGRAFICO, COMPRENDENDO GIà ENTRAMBE LE DIREZIONI
//derivata seconda come prodotto di una derivata forward e una backward in una certa direzione mu
double *sec_der_mio(double *phi, int N, double a){ //N è il numero di punti in una direzione, quindi il mio vettore phi, espresso con l'indice lessicografico, ha N*N componenti
double *v = malloc(N*N*sizeof(double));
       	for (int i=0; i<(N*N); i++){
	 *(v+i) = (*(phi+step(i, 0, 1, N)) + *(phi+step(i, 0, -1, N)) + *(phi+step(i, 1, 1, N)) + *(phi+step(i, 1, -1, N)) -((*(phi+i))*4))/(a*a);}
   return v;
       	} 


double *oper_mio(double *phi, int N, double a, double m){ //N è il numero di punti in una direazione del mio reticolo. Il vettore phi, espresso con l'indice lessicografico, ha N*N componenti
	double *v = malloc(N*N*sizeof(double));
	sec_der(phi, v, N, a);
       for (int i=0; i<(N*N); i++){
	       *(v+i) += (a*m*m)*(*(phi+i));}
	       return v;}	       
		

void sec_der(double *phi, double *v, int N, double a)
{
    for (int i = 0; i < N*N; i++){
        v[i] =
            (phi[step(i,0, 1,N)] +
             phi[step(i,0,-1,N)] +
             phi[step(i,1, 1,N)] +
             phi[step(i,1,-1,N)]
             - 4.0*phi[i])/(a*a);
    }
}

void oper(double *phi, double *v, int N, double a, double m)
{
    sec_der(phi, v, N, a);
    for (int i = 0; i < N*N; i++){
        v[i] = -v[i] + a*m*m*phi[i];
    }
}




double scalar_prod(double *phi, double *psi, int N){ //mi serve per poter usare il conjugate gradient
						     //N è la dimensione dei due vettori, NON è il numero di punti nel mio reticolo. Quindi se uso vettori con indice lessicografico riferito a un reticolo bidimensionale, dovrò usare N*N
        double scalar = 0.0; 
	for (int i=0; i<N; i++){
              scalar += *(phi+i) * (*(psi+i));}
	return scalar;}



double *delta_K(int N)	//delta di kronecker
{       double *delta =  malloc(N*N*sizeof(int));
	int *v = malloc(2*sizeof(int)); 
	for (int i=0; i<(N*N); i++){
	int x, y; inv_lexi(i, N, &x, &y); *v = x; *(v+1) = y;
	//int *v = inv_lexi(i, N);
	double tolerance = 0.000001;
	if (v[0]<=tolerance && v[1]<=tolerance){
		*(delta+i) = 1;}
		else{
		     *(delta+i) = 0;
		}
		free (v);
		v = NULL;
	}
       	return delta;		
	}

double abs_double(double num){
	double zero = 0.0000001;
	if (num>zero){return num;}
	if (num<(-zero)){return -num;}
	else{return 0;}}
	
void oper_lam(double *phi, double *v, int N, double a, double m, double lambda){
	oper(phi, v, N, a, m);
	for (int i=0; i<(N*N); i++){
		*(v+i) += lambda*(pow(*(phi+i), 4));}} //e in teoria basta, no?

