//BOOT_LIB.H

#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#include "boot_lib.h"



//questo file dovrà essere una LIBRERIA

//devo DEFINIRE il tipo struttura che chiamo sample_t
//typedef struct{
   // int N;     //numero di misure della grandezza A
//    double mean; double err; double *f;  
//} sample_t; 

//funzione che alloca l'array f che contiene le misure della grandezza relativa al sample
void sample_alloc(int N, sample_t *s)
{
	s->N=N;
	s->f=(double *)malloc(N*sizeof(double));
}

//funzione che legge da file e mette i dati del file all'interno del sample
void sample_read_fromfile(FILE *in, sample_t *s)
{
	int i,N;

	fscanf(in,"%d\n",&N);

	sample_alloc(N,s);

	for(i=0;i<s->N;++i)
		fscanf(in,"%lf\n",s->f+i);
}

//mi creo ora la funzione che restituisce la media di un sample
void sample_mean(sample_t *s)
{double sample_mean = 0.;
	for (int i=1;i<s->N;++i)
	{sample_mean +=s->f[i];}
        sample_mean/=s->N;
        s->mean = sample_mean;}
//creo inoltre la funzione che calcola l'errore su un sample
void sample_err(sample_t *s)
{double err_sample = 0.;
	for (int i=1; i<s->N;++i)
	{err_sample+=pow(((s->f[i])-(s->mean)), 2);}
	err_sample/= s->N;
	err_sample = sqrt(err_sample);
	s->err = err_sample;}

//devo creare praticamente da zero il sample C (ho solo media e errore come dati di partenza)
//algoritmo di Box-Muller (generatore di numeri random con distribuzione gaussiana)
void sample_create(sample_t *s, int N, double mean, double err)
{ //sample_t *s; //mi creo intanto il puntatore al sample che devo creare? o quello è qualcosa che devo defniire fuori? mi sa che devo averlo già
  s->mean = mean;
  s->err = err;
  s->N = N;
  s->f=(double *)malloc(N*sizeof(double));
  double pi = 3.1415926535;
  //qui sta effettivamente box-muller
  for (int k = 0; k<N;k++){
	double i = (double) rand() / RAND_MAX; //ATTENZIONE: se non riscrivo il secondo double (quello tra parentesi), rand()/RAND_MAX è una divisione fra interi quindi mi ridà praticamente sempre 0 o un altro valore inutile. devo quindi forzarla a restituire un double.
        double j = (double) rand() / RAND_MAX;
        double r_BM = sqrt(-2*log(i)) * cos(2*pi*j);
        s->f[k] = r_BM*err + mean;      
}}


void bootstrap(sample_t *s, sample_t *s_fin, int N_boot)
{    double *f_new = (double *)malloc(N_boot * sizeof(double));
    for (int j = 0; j < N_boot; j++) {
        double fr_new = 0.0;
        for (int i = 0; i < (s->N); i++) {
            int r = rand() % s->N;   //  indice casuale in [0, s->N - 1]: prima avevo scritto r = (int) rand() / s->N; che però mi genera segmentation fault perché non genera numeri random nell'intervallo che voglio io ma fra 0 e RAND_MAX (circa 2 miliardi) diviso N (circa 10000) quindi fra 0 e 200000 circa, ben oltre il numero di elementi contenuti nel mio sample A o B  
            fr_new += s->f[r];
        }
        f_new[j] = fr_new / s->N;   //così costruito, ogni f_new[j] è una media "deviata" del sample di partenza.
    }

    //free(s->f);
    //s->f = f_new;
    //s->N = N_boot;
    s_fin->f = f_new;
    s_fin->N = N_boot;
    sample_mean(s_fin);
    sample_err(s_fin); //non credo di dover modificare la definizione dell'errore perché se delta_b^2 è uguale a quello che ho scritto sul quaderno, non dovrebbe essere un errore diverso da quello che mi calcolavo già. Nel limite N->infinito, l'errore sulla media del sample di partenza e l'errore sul sample bootstrappato dovrebbero convergere. 
}

//io non ho capito se la versione corretta del bootstrap è quella di Tantalo o quella di Wikipedia. Se fosse quella di Tantalo (bootstrap) avrei che di fatto l'errore è l'errore sulla media del sample, non sul sample in sé, quindi ha senso che mi vada a crollare rispetto all'errore di partenza e che dimiuisca sempre di più all'aumentare di N_boot. Ma se invece voglio che l'errore salga fino a stabilizzarsi quando gli effetti dell'autocorrelazione svaniscono, allora mi sembra che abbia più senso usare la versione di Wikiepdia. Qui sotto creo una funzione bootstrap_new con la versione di Wikipedia:

void bootstrap_new(sample_t *s, int N_boot)
{ double * vec_mean = (double*)malloc(N_boot*sizeof(double));
 // double * vec_err = (double*)malloc(N_boot*sizeof(double));
  double err_tot = 0.0;
	for (int j = 0; j<N_boot; j++){
	double mean = 0.0;
//	double*temp_vec = (double*)malloc(s->N*sizeof(double)); //vettore temporaneo in cui storo i valori resamplati: in realtà non mi serve e occupa solo memoria inutilmente
	for (int i=0;i<s->N;i++)
	{int r = rand() % s->N;
	mean += s->f[r];
//	temp_vec[i] = s->f[r];
	}
	mean /= s->N;
	vec_mean[j] = mean;}
//	double error = 0.0;
	double mean_tot = 0.0; 
	for (int j=0; j<N_boot; j++){
        mean_tot +=vec_mean[j];}
	mean_tot /= N_boot;
        
//for(nt i=0;i<s->N;i++)	{
//	error +=pow((temp_vec[i]-mean), 2);}
//	vec_err[j] = sqrt(error/s->N);
//	free(temp_vec);
//	err_tot += vec_err[j]; }
        for (int j=0; j<N_boot; j++) {
		err_tot += pow((vec_mean[j] - mean_tot), 2); }
	err_tot /= N_boot;
	err_tot = sqrt(err_tot);
        free(s->f);
//	free(s->N);
//	free(s->err);
	s->f = vec_mean; //a sto punto mi sembra l'unica cosa che potrei metterci. Così facendo, l'unica cosa che sto modificando rispetto a prima è l'errore, perché gli elementi del vettore bootstrappato sono gli stessi di prima.
        s->N = N_boot;
	s->err = err_tot; //devo scriverlo manualmente e non con sample_err perché quest'ultima mi restituirebbe la media dell'errore, come in bootstrap.
        sample_err(s); //provo ad annullare tutta la pippa con err_tot e a calcolare l'errore del sample direttamente (a questom punto dovrebbe essere uguale)
	sample_mean(s);}

