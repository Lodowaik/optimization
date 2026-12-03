#include <stdio.h>
#include <math.h>
#include <stdlib.h>             

#include "sample.h"
#include "boot_lib.h"


//devo importare i dati di bootA, bootB e bootC per ricrearmi qui i sample che mi servono. 

//Funzione che mi converte il file dati bootA/bootB/bootC in un sample_A/B/C: devo utilizzare lo struct sample_t come nuova forma del dato (struct che prendo dalla libreria insieme alle funzioni necessarie per calcolare sample_mean, sample_err ecc)
//void read_sample_mio(sample_t *s){
        //int num = 0;
	////leggendo dal file, num è il numero di elementi presenti nel file
	//double *f = (double*) malloc (num*sizeof(double));
	////ciclo su num per riempire il vettore f
	//sample_mean(s);
	//sample_err(s);
	//s->N = num;
//}


void Function(int nsteps, sample_t *sA, sample_t *sB, sample_t *sC){
	int t = 10;
	double delta_t = t/nsteps;
	double *F = (double *) malloc(nsteps*sA->N*sizeof(double));
	double *F1 = (double *) malloc(nsteps*sizeof(double));
	for (int i=0; i<nsteps; i++){
	int sum = 0;
	for (int j=0; j<sA->N; j++){
        F[i*sA->N+j] = sA->f[j]*sin(sB->f[j]*delta_t*i)+sC->f[j];
	sum += F[i*(sA->N)+j];
       	}
	F1[i] = sum/sA->N;
	}
}

void function(sample_t *sA, sample_t *sB, sample_t *sC, sample_t *F_t, int t){
	//double *F = malloc(sA->N*sizeof(double));
	for (int i=0; i<sA->N; i++){
	     F_t->f[i] = sA->f[i]*cos(sB->f[i] * t) + sC->f[i];}
	     sample_mean(F_t);
	     sample_err(F_t);}
	      
	
	

void Func_2(int nsteps, sample_t *sA, sample_t *sB, sample_t *sC){
	 int t = 10;
        double delta_t = t/nsteps;
        double *F2 = (double *) malloc(nsteps*sizeof(double));
        for (int i=0; i<nsteps; i++){
	F2[i] = sA->mean*sin(sB->mean*delta_t*i)+sC->mean;
	}
}

int main(){
	
 sample_t sA_boot, sB_boot, sC_boot;

 FILE *in;

 in=fopen("bootA.dat","r");
 sample_read_fromfile(in,&sA_boot);
 sample_mean(&sA_boot);
 sample_err(&sA_boot);
 printf("The sample mean of the bootstrapped sample A is %.2f\n", sA_boot.mean);
 printf("The sample error of the bootstrapped sample A is %.4f\n", sA_boot.err);
 printf("Bootstrapped sample A contains %d elements\n\n\n", sA_boot.N);
 fclose(in);
	
 in=fopen("bootB.dat","r");
 sample_read_fromfile(in,&sB_boot);
 sample_mean(&sB_boot);
 sample_err(&sB_boot);
 printf("The sample mean of the bootstrapped sample A is %.2f\n", sB_boot.mean);
 printf("The sample error of the bootstrapped sample A is %.4f\n", sB_boot.err);
 printf("Bootstrapped sample A contains %d elements\n\n\n", sB_boot.N);
 fclose(in);
		
 in=fopen("bootC.dat","r");
 sample_read_fromfile(in,&sC_boot);
 sample_mean(&sC_boot);
 sample_err(&sC_boot);
 printf("The sample mean of the bootstrapped sample A is %.2f\n", sC_boot.mean);
 printf("The sample error of the bootstrapped sample A is %.4f\n", sC_boot.err);
 printf("Bootstrapped sample A contains %d elements\n\n\n", sC_boot.N);
 fclose(in);
	
sample_t F_t;
sample_alloc(sA_boot.N, &F_t);
for (int t=0; t<10; t++){
	function(&sA_boot, &sB_boot, &sC_boot, &F_t, t);
	const char *b = "F_t.dat";
    //qui provo a fare il file di output del sample F_t
     FILE *output_file = fopen(b, "w");
     if (output_file == NULL) { // Check open
    printf("Error opening output file");
    return 1;
     }  //serve per il debugging
    // Write the results to the output file
    // fprintf(output_file, "t\n");
    fprintf(output_file, "%d\n", F_t.N);
    for (int j = 0; j < sA_boot.N; j++) {
         fprintf(output_file, "%.3f\n", F_t.f[j]);
 }
 fclose(output_file);
}
//da correggere perché mi copia su file solo i valori di F_t relativi a t=0.
	
	
	
	
	
	//int nsteps = 10;
        //read_sample(sample_A *sA);
	//read_sample(sample_B *sB);
	//read_sample(sample_C *sC);
        //Function(nsteps, sample_A *sA, sample_B *sB, sample_C *sC);
	////printare il vettore F1 su un file .dat
        //Func_2(nsteps, sample_A *sA, sample_B *sB, sample_C *sC);
        ////printare anche il vettore F2	




////DEVO PRIMA CONTARE IL NUMERO DI LINEE CIOÈ DI ELEMENTI DEL FILE, POI CREARE IL VETTORE CIOÈ ALLOCARE MEMORIA, E SOLO INFINE RIEMPIRE IL VETTORE.
//const char *b = "bootA.dat";
//int count_lines(b)
//{
    //FILE *f = fopen(b, "r");
    //if (!f) {
        //perror("fopen");
        //return -1;
    //}

    //int count = 0;
    //double tmp;
    //while (fscanf(f, "%lf", &tmp) == 1) {
        //count++;
    //}

    //fclose(f);
    //return count;
//}

////ORA POSSO ALLOCARE IL VETTORE
//int N = count_lines("bootA.dat");
//if (N <= 0) {
    //fprintf(stderr, "Errore: file vuoto o non valido\n");
    //exit(1);
//}

//double *vec = malloc(N * sizeof(double));
//if (!vec) {
    //perror("malloc");
    //exit(1);
//}

////ORA POSSO METTERE I DATI DEL FILE NEL VETTORE
//FILE *f = fopen("bootA.dat", "r");
//if (!f) {
    //perror("fopen");
    //exit(1);
//}

//for (int i = 0; i < N; i++) {
    //if (fscanf(f, "%lf", &vec[i]) != 1) {
        //fprintf(stderr, "Errore lettura dato %d\n", i);
        //exit(1);
    //}
//}

//fclose(f);



	return 0;}



