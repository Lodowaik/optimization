//LIBRERIA_SAMPLE.H DELL'ESERCIZIO DEL BOOTSTRAP


#include <stdio.h>
#include <math.h>
#include <stdlib.h>


#ifndef SAMPLE_H
#define SAMPLE_H

//devo DEFINIRE il tipo struttura che chiamo sample_t
//devo DEFINIRE il tipo struttura che chiamo sample_t
typedef struct{
    int N;     //numero di misure della grandezza A
    double mean;
    double err;
    double *f;
   // double *f_A = (double *) malloc(N_A * sizeof(double)); // puntatore che mi rappresenterà il vettore in cui mi scrivo i valori di A (?)
} sample_t; 

#endif
