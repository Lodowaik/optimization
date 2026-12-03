#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#include "sample.h"
#include "boot_lib.h"

//Bootstrap
//Ho un sample di dati della misura A, un sample della misura B e so quanto valgono il valor medio della grandezza C e il valore del suo errore.Vogliamo il plot della grandezza F = A*sin(B*t)+C in funzione del tempo.
        

int main (){

 sample_t sA,sB;

 FILE *in;

 in=fopen("sample_A.txt","r");
 sample_read_fromfile(in,&sA);
 sample_mean(&sA);
 sample_err(&sA);
 printf("The sample mean of the sample A is %.2f\n", sA.mean);
 printf("The sample error (error on the mean) of the sample A is %.2f (%.6f)\n", sA.err, sA.err/sqrt(sA.N));
 printf("Sample A contains %d elements\n\n\n", sA.N);
 fclose(in);

 in=fopen("sample_B.txt","r");
 sample_read_fromfile(in,&sB);
 sample_mean(&sB);
 sample_err(&sB);
 printf("The sample mean of the sample B is %.2f\n", sB.mean);
 printf("The sample error (error on the mean) of the sample B is %.2f (%.6f)\n", sB.err, sB.err/sqrt(sB.N));
 printf("Sample B contains %d elements\n\n\n", sB.N);
 fclose(in);


 
int N_boot = sB.N;

printf("For N_boot equal to %d I have:\n", N_boot);
sample_t sA_boot, sB_boot;
bootstrap(&sA, &sA_boot, N_boot);
printf("The sample mean (error) of the bootstrapped (N_boot = %d) sample A is %.2f (%.6f)\n", sA_boot.N,  sA_boot.mean, sA_boot.err);
bootstrap(&sB, &sB_boot, N_boot);
printf("The sample mean (error) of the bootstrapped (N_boot = %d) sample B is %.2f (%.6f)\n\n\n", sB_boot.N,  sB_boot.mean, sB_boot.err);

const char *b = "bootA.dat";
//qui provo a fare il file di output del sample A bootstrappato
FILE *output_file = fopen(b, "w");
if (output_file == NULL) { // Check open
    printf("Error opening output file");
    return 1;
  }  //serve per il debugging
 // Write the results to the output file
 // fprintf(output_file, "t\n");
  fprintf(output_file, "%d\n", sA_boot.N);
  for (int j = 0; j < N_boot; j++) {
         fprintf(output_file, "%.3f\n", sA_boot.f[j]);
 }
 fclose(output_file);

const char *c = "bootB.dat";
//qui provo a fare il file di output del sample A bootstrappato
FILE *output_fileb = fopen(c, "w");
if (output_file == NULL) { // Check open
    printf("Error opening output file");
    return 1;
  }  //serve per il debugging
 // Write the results to the output file
 // fprintf(output_file, "t\n");
 fprintf(output_fileb, "%d\n", sB_boot.N);
  for (int j = 0; j < N_boot; j++) {
         fprintf(output_fileb, "%.3f\n", sB_boot.f[j]);
 }
 fclose(output_fileb);

N_boot += 100;
printf("For N_boot equal to %d I have:\n", N_boot);
bootstrap(&sA, &sA_boot, N_boot);
printf("The sample mean (error) of the bootstrapped (N_boot = %d) sample A is %.2f (%.6f)\n", sA_boot.N, sA_boot.mean, sA_boot.err);
bootstrap(&sB, &sB_boot, N_boot);
printf("The sample mean (error) of the bootstrapped (N_boot = %d) sample B is %.2f (%.6f)\n\n\n", sB_boot.N,  sB_boot.mean, sB_boot.err);

      
 
sample_t sC; //dichiaro il nuovo sample così da avere un indirizzo di memoria da dare in pasto alla funzione sample_create
sample_create(&sC, 15800, 4.4, 1.2);
sample_mean(&sC);
sample_err(&sC);
printf("The sample C just created has %d elements in it and mean and error (error on the mean) equal to %.2f, %.2f (%.6f)\n", sC.N, sC.mean, sC.err, sC.err/sqrt(sC.N)); 
sample_t sC_boot;
bootstrap(&sC, &sC_boot, 15800);
printf("The sample mean (error) of the bootstrapped (N_boot = %d) sample C is %.2f (%.6f)\n", sC_boot.N,  sC_boot.mean, sC_boot.err);

const char *d = "bootC.dat";
//qui provo a fare il file di output del sample A bootstrappato
FILE *output_filec = fopen(d, "w");
if (output_filec == NULL) { // Check open
    printf("Error opening output file");
    return 1;
  }  //serve per il debugging
 // Write the results to the output file
 // fprintf(output_file, "t\n");
  fprintf(output_filec, "%d\n", sC_boot.N);
  for (int j = 0; j < 15800; j++) {
         fprintf(output_filec, "%.3f\n", sC_boot.f[j]);
 }
 fclose(output_filec);


bootstrap(&sC, &sC_boot, 15900);
printf("The sample mean (error) of the bootstrapped (N_boot = %d) sample C is %.2f (%.6f)\n", sC_boot.N,  sC_boot.mean, sC_boot.err);

return 0;}	



