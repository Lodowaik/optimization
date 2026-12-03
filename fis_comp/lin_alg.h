#include <stdio.h>
#include <math.h>
#include <stdlib.h>



//Qui devo solamente definire le funzioni alla base dell'algebra lineare che mi serve per questo problema.
//
//Reticolo bidimensionale, quadrato
//questo file dovrà essere una LIBRERIA

#ifndef LIN_ALG_H
#define LIN_ALG_H

//double *f_der(double *phi, double a, int mu); //derivata in avanti (forward derivative): sarà (phi(x+a)-phi(x))/a, dove phi è un vettore, x è un certo a*n (con n intero), a è il passo reticolare e mu la direzione su cui mi sposto (orizzontale o verticale, dato che il mio reticolo è bdiimensionale)
double *b_der(double *phi, double a, int mu); //derivata in avanti (backward derivative): sarà (phi(x)-phi(x-a))/a, dove phi è un vettore, x è un certo a*n (con n intero), a è il passo reticolare e mu la direzione su cui mi sposto (orizzontale o verticale, dato che il mio reticolo è bidimensionale)
double *sec_der_mio(double *phi, int N, double a); //derivata seconda come prodotto di una derivata forward e una backward in una certa direzione mu 
double scalar_prod(double *phi, double *psi, int N); //prodotto scalare (mi serve per fare il conjugate gradient)
double *delta_K(int N);
double *oper_mio(double *phi, int N, double a, double m);
//double mod(double *phi, int N); //funzione che mi restituisce il modulo di un vettore con N componenti
//anzi: in realtà non dovrebbe servire perchè dovrebbe essere sufficiente scalar_prod applicato allo stesso vettore
double abs_double(double num); //funzione che mi restituisce il valore assoluto di un double (devo definirla a mano perchè abs di per sé funziona solo con gli int ed è un int essa stessa
void sec_der(double *phi, double *v, int N, double a);
void oper(double *phi, double *v, int N, double a, double m);
void oper_lam(double *phi, double *v, int N, double a, double m, double lambda);
#endif


