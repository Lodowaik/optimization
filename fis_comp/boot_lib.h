//LIBRERIA.H DELL'ESERCIZIO DEL BOOTSTRAP


#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "sample.h"

#ifndef BOOT_LIB_H
#define BOOT_LIB_H

//funzione che alloca l'array f che contiene le misure della grandezza relativa al sample
void sample_alloc(int N, sample_t *s);

//funzione che legge da file e mette i dati del file all'interno del sample
void sample_read_fromfile(FILE *in, sample_t *s);

//mi creo ora la funzione che restituisce la media di un sample
void sample_mean(sample_t *s);

//creo inoltre la funzione che calcola l'errore su un sample
void sample_err(sample_t *s);

//devo creare praticamente da zero il sample C (ho solo media e errore come dati di partenza)
//algoritmo di Box-Muller (generatore di numeri random con distribuzione gaussiana)
void sample_create(sample_t *s, int N, double mean, double err);


void bootstrap(sample_t *s, sample_t *s_fin, int N_boot);

//io non ho capito se la versione corretta del bootstrap è quella di Tantalo o quella di Wikipedia. Se fosse quella di Tantalo (bootstrap) avrei che di fatto l'errore è l'errore sulla media del sample, non sul sample in sé, quindi ha senso che mi vada a crollare rispetto all'errore di partenza e che dimiuisca sempre di più all'aumentare di N_boot. Ma se invece voglio che l'errore salga fino a stabilizzarsi quando gli effetti dell'autocorrelazione svaniscono, allora mi sembra che abbia più senso usare la versione di Wikiepdia. Qui sotto creo una funzione bootstrap_new con la versione di Wikipedia:

void bootstrap_new(sample_t *s, int N_boot);

#endif
