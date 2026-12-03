//MAIN1.C: PRIMA PROVA DI SOLVER 

#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#include "lin_alg.h"
#include "geometria.h"

//Reticolo bidimensionale, quadrato


double a = 1;//passo reticolare in ogni direzione 
int N = 10; //numero di punti per ogni direzione del reticolo
double m = 0.1; //massa
		//
int main(){
double **vec = (double**)malloc(N*sizeof(double*));
for (int i=0; i<N; i++){
	vec[i] = (double*)malloc(N*sizeof(double)); }

double *phi = (double*)malloc(N*N*sizeof(double));

for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
    //*(*(vec+i)+j) = rand() % (10000 + 1); //così inizializzo il vettore con numeri random compresi fra 0 e 10000
    *(*(vec+i)+j)= (double)rand() / RAND_MAX;
    *(phi+lexi(i, j, N)) = *(*(vec+i)+j); //questa dovrebbe essere la conversione da matrice a vettore(spero)
   // printf("Cartesiane: %d, %d; lessicografico: %d; valore: %f\n",i, j, lexi(i,j,N), *(*(vec+i)+j)); 
   }}

//double *v = sec_der(phi, N, a);
//printf("%f\n", *(v));

//double *delta = delta_K(N);
double *delta = malloc(N*N*sizeof(double));
for (int i=0; i<N*N; i++) {delta[i] = 0.0;}
delta[0] = 1.0;   // sorgente nel punto (0,0)
//MEGLIO CHE MI DEFINISCO LA DELTA IN MODO ESPLICITO

//DEVO TROVARE IL CODICE PER L'INVERSIONE DI UNA MATRICE SPARSA PER FARE L'INVERSA E CONTROLLARE CHE EFFETTIVAMENTE LA DELTA DI KRONECKER PER L'INVERSO DELL'OPERATORE MI DA' IL CAMPO DI PARTENZA? CHE DEVO FARE ESATTAMENTE A QUESTO PUNTO?
//IL CAMPO VA INIZIALIZZATO CON VALORI RANDOM, GIUSTO? QUI SONO COMPRESI TRA 0 E 1, MA IN TEORIA POSSO ESTENEDERE QUESTO RANGE (ANCHE A NUMERI NEGATIVI, NO?), GIUSTO?
//
//
//
//INIZIALIZZO IL CAMPO PHI CON VALORI RANDOM COMPRESI TRA 0 E 1 (GIA' FATTO SOPRA)
//QUI SCRIVO IL SOLVER IN TERMINI DI CONJUGATE GRADIENT:

double tolerance = pow(10, -1);
printf("Tolleranza: %f\n", tolerance);
double diff;
double *r0 = malloc(N*N*sizeof(double));
double *p0 = malloc(N*N*sizeof(double));
double *oper_phi = malloc(N*N*sizeof(double));

//for (int i=0; i<(N*N); i++){*(phi+i) = 0;} //PROVO AD INIZIARE CON PHI=0 (E DI CONSEGUENZA r0=B CIOÈ DELTA?)

oper(phi, oper_phi, N, a, m);
for (int i=0; i<(N*N); i++){
           *(r0+i) = *(delta+i) - (*(oper_phi+i));
           *(p0+i) = *(r0+i); }

int K=0;
diff = scalar_prod(r0, r0, N*N);
double *p = malloc(N*N*sizeof(double));
double *r = malloc(N*N*sizeof(double));
for (int i=0; i<(N*N); i++){
	*(p+i) = *(p0+i);
	*(r+i) = *(r0+i);}
double val_ass = abs_double(diff);
double *oper_p = malloc(N*N*sizeof(double));
double *phi1 = malloc(N*N*sizeof(double));
double *r1 = malloc(N*N*sizeof(double));
double *p1 = malloc(N*N*sizeof(double));
double alfa; 
double beta;
double denom_p;
double denom_r;
do {    oper(p, oper_p, N, a, m);
	    denom_p = scalar_prod(p, oper_p, N*N);
	   if (fabs(denom_p) < 1e-14) break;
       alfa = scalar_prod(r, r, N*N)/denom_p;
	 
	  for (int i=0; i<(N*N); i++){
	  *(phi1+i) = *(phi+i) + alfa*(*(p+i));}
	  
	  for (int i=0; i<(N*N); i++){
		 // oper(phi, oper_phi, N, a, m);
		  *(r1+i) = *(r+i) - alfa*(*(oper_p+i));}
          //*(r1+i) = *(r+i) - alfa*(*(oper(p, N, a, m)+i));}
	  diff = scalar_prod(r1, r1, N*N);
	  denom_r = scalar_prod(r, r, N*N);
	   if (fabs(denom_r) < 1e-14) break;
	  beta = scalar_prod(r1, r1, N*N)/denom_r;
	
	for (int i=0; i<(N*N); i++){
       *(p1+i) = *(r1+i) + beta*(*(p+i));}
       for (int i=0; i<(N*N); i++){
	*(p+i) = *(p1+i);
        *(r+i) = *(r1+i);
        *(phi+i) = *(phi1+i);}       
       //val_ass = abs_double(diff);	       	       
K++;
} while (diff>tolerance); 
free(p1); p1 = NULL;
free(r1); r1 = NULL;
free(phi1); phi1 = NULL;
oper(phi, oper_phi, N, a, m); //così da avere l'ultimo oper_phi aggiornato


printf("Convergenza raggiunta in %d iterazioni\n", K);
printf("Differenza finale: %f \n", diff);
for (int i=0; i<(N*N); i++){
	//printf("%f   ", *(oper_phi+i) - *(delta+i));
	}

//QUI COSTRUISCO IL VETTORE DI SLICING C_X1
int x1, x2;
double *C_x1 = malloc(N*sizeof(double));
for (int i=0; i<(N*N); i++){
	inv_lexi(i, N, &x1, &x2);  
	C_x1[x1] += phi[i];}
	
printf("\n Valori di C_x1: \n");
for (int j=0; j<N; j++){
	//printf("%f   ", C_x1[j]);
	}


//ESPORTO SU FILE I VALORI DI C_X1
	
const char *b = "data_C_x1.dat";
FILE *output_file = fopen(b, "w");
if (output_file == NULL) { // Check open
    printf("Error opening output file");
    return 1;
  }  //serve per il debugging
 // Write the results to the output file
  fprintf(output_file, "x1      C_x1     \n");
  for (int j = 0; j < N; j++) {
         fprintf(output_file, "%d      %.4f   \n", j, C_x1[j]);
   }	
	
	
	
	
	  
	

//PROVO ORA A INVERTIRE LA MATRICE "OPERATORE" COSÌ DA VERIFICARE CHE PHI = A^(-1)*B (DEVE B È LA DELTA)
double **matrix = (double**)malloc(N*sizeof(double*));
for (int i=0; i<N; i++){
	matrix[i] = (double*)malloc(N*sizeof(double)); } //ho costruito così una matrice n*n
for (int i=0; i<N; i++){
	for (int j=0; j<N; j++){
		*(*(matrix+i)+j) = 0.0;
		//printf("%f    ", *(*(matrix+i)+j));
		}}


printf("Entrate della matrice di partenza:\n");
int i;
int x_dx, y_dx, x_sx, y_sx, x_up, y_up, x_dn, y_dn;
for (int x=0; x<N; x++){
	for (int y=0; y<N; y++){
        i = lexi(x, y, N);
        inv_lexi(step(i, 0, 1, N), N, &x_dx, &y_dx);   //uno a destra
        inv_lexi(step(i, 0, -1, N), N, &x_sx, &y_sx);   //uno a sinistra
        inv_lexi(step(i, 1, 1, N), N, &x_up, &y_up);   //uno in alto
        inv_lexi(step(i, 1, -1, N), N, &x_dn, &y_dn);   //uno in basso
        *(*(matrix+x_dx)+y_dx) += 1/(a*a);
        *(*(matrix+x_sx)+y_sx) += 1/(a*a);
        *(*(matrix+x_up)+y_up) += 1/(a*a);
        *(*(matrix+x_dn)+y_dn) += 1/(a*a);
        *(*(matrix+x)+y) += -4/(a*a);}}
for (int x=0; x<N; x++){
	for (int y=0; y<N; y++){
        printf("%f    ", *(*(matrix+x)+y));
   }}

//evidentemente non funziona        
//LA MATRICE CHE UTILIZZO QUI SOTTO DEVE ESSERE L'INVERSA DI QUELLA CHE HO APPENA CREATO


    
double *phi_prova = malloc(N*N*sizeof(double));  //phi di prova con indice lessicografico
double **phi_mat = (double**)malloc(N*sizeof(double*));
for (int i=0; i<N; i++){
	phi_mat[i] = (double*)malloc(N*sizeof(double)); } //ho costruito così una matrice n*n: phi di prova con coordinate cartesiane
for (int i=0; i<N; i++){
	for (int j=0; j<N; j++){
		*(*(phi_mat+i)+j) = 0.0;}}
int x_prova, y_prova; //variabili di appoggio
for (int i=0; i<N; i++){
	for (int j=0; j<N; j++){
         inv_lexi(i+N*j, N, &x_prova, &y_prova);  //in effetti così scritti x,y e x_prova, y_prova sono uguali
         *(*(phi_mat+x_prova)+y_prova) = *(*(matrix+i)+j) * *(delta+i+N*j);
         *(phi_prova+i+N*j) = *(*(phi_mat+x_prova)+y_prova);
         //printf("%f    ", *(phi+i+N*j) - *(phi_prova+i+N*j));
         }}


    return 0;
}

 

