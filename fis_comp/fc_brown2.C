#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

//Brownian motion
//per nsteps=20 e ntraj=1000 ottengo il risultato D_exp = 0.0066 (finora il migliore, gli altri sfaciolano), che comunque non è proprio vicinissmo a D_theory = 0.0025 se proprio vogliamo essere puntigliose vez
//sotto quello 0.0066 non riesco ad andare
//per nsteps = 200 e ntraj = 10000 mi dà segmentation fault (aka troppa roba nella stack memory) -> devo lavorare in heap se voglio usare numeri del genere, o almeno devo provare a ottimizzare il codice
//
         int nsteps = 200;  //number of time steps per trajectory
         int ntraj = 10; // number of independent trajectories (=particles): for ntraj>1, forse ha più senso fare un array e quindi un array di array (quando andremo a visualizzare la simulazione del moto in 2D, lo faremo per una singola particella tanto, giusto?)
//oppure potrei usare un solo vettore lunghissimo di lunghezza multipla di nsteps e rimettere a zero le posizioni x e y ogni nsteps         
	
//obv tutta sta roba può sicuramente essere ottimizzata visto che ho il sospetto di star calcolando più volte le stesse cose. btw per ora mi basta che funzioni
//
	 double a = 1; //step lenght
         double dt = 1; //time step
double D_theory(double dt, double a){
        return 0.25 * a * a / dt;
   }




int main() {  double t[nsteps]= {0};  //time vector, from 0 to (nsteps-1)*dt
	     // double MSD_avg[nsteps?]; //ensemble-averaged mean square displacement
	      double r_quadro[nsteps*ntraj]={0}; // Array initialized to {0, ..., 0}, representing r_quadro ad ogni time step and for every particle
              double MSD_sum[nsteps]={0};	 // Array initialized to {0, ..., 0}, representing la somma su tutte le traiettorie (=particelle) di rquadro per ogni tempo t
	      double MSD_avg[nsteps]={0};        // Array initialized to {0, ..., 0}, representing la media su tutte le traiettorie (=particelle) di rquadro per ogni tempo t
	      double x[nsteps*ntraj]={0}; // Array initialized to {0, ..., 0}, representing x position
	      double y[nsteps*ntraj]={0}; // Array initialized to {0, ..., 0}, representing y position;
           //   double rqmt = 0.; //<r(t)^2>
           
	      if (ntraj>0.01) {printf("1: Fin qui ok!\n");}
	
	    for (int i = 0; i < nsteps; i++) {
        t[i] = i * dt;}

	    if (t[5]>0.001) {printf("2: Fin qui ok!\n");}
            
	    for (int j = 0; j < ntraj; j++) {
              
	    for (int i = 0; i < nsteps; i++)  {
         //random number generator:
    double r;
    r =(double) rand() /RAND_MAX ;   // random number in [0, 1)
   // printf("%f\n", r);
      
      x[j*nsteps] = 0.;
      y[j*nsteps] = 0.;

    if (-0.00001<=r<0.25)  { //move right: x=x+1
	x[j*nsteps+i+1] = x[j*nsteps+i] + a;
	y[j*nsteps+i+1] = y[j*nsteps+i];
    }
    
    else if (0.25<=r<0.5){ //move left: x=x-1
    x[j*nsteps+i+1] = x[j*nsteps+i] - a;
        y[j*nsteps+i+1] = y[j*nsteps+i]; }

    else if (0.5<=r<0.75){ //move up: y=y+1
   x[j*nsteps+i+1] = x[j*nsteps+i];
        y[j*nsteps+i+1] = y[j*nsteps+i] + a; }

    else{ //move down: y=y-1
     x[j*nsteps+i+1] = x[j*nsteps+i];
        y[j*nsteps+i+1] = y[j*nsteps+i] - a;  } 

	  x[j*nsteps] = 0.;
      y[j*nsteps] = 0.;   //li rimetto per sicurezza

 //  printf("Posizione della particella %d al tempo %.2f: x = %.2f, y = %.2f\n", j+1,  t[i], x[j*nsteps+i], y[j*nsteps+i]);    
//per ora silenzio il print perché sennò mi esce uno sbrago di righe a schermo

//mo devo calcolarmi l'r quadro di displacement
 r_quadro[j*nsteps+i] = x[j*nsteps+i]*x[j*nsteps+i] + y[j*nsteps+i]*y[j*nsteps+i];
 
	   // MSD_sum[i] = MSD_sum[i] + r_quadro[j*nsteps+i];
	   // MSD_avg[i] = MSD_sum[i]/ntraj;
	    
	     }
	          x[j*nsteps] = 0.;
      y[j*nsteps] = 0.;   //li rimetto per sicurezza

	    }

   for (int j = 0; j < 2; j++) {
          for (int i = 0; i < 10; i++){
             printf("Posizione della particella %d al tempo %.2f: x = %.2f, y = %.2f\n", j+1,  t[i], x[j*nsteps+i], y[j*nsteps+i]);
	   }}

  
   
   double num = 0.; //numeratore di D_exp
   double den = 0.; //denominatore di D_exp
   for (int i = 0; i < nsteps; i++) {
	  for (int j = 0; j < ntraj; j++){ 
	  MSD_sum[i] = MSD_sum[i] + r_quadro[j*nsteps+i]; }

	    MSD_avg[i] = MSD_sum[i]/ntraj;
	   num = num + t[i]*MSD_avg[i];
           den = den + t[i]*t[i];
   } 
  num = nsteps * num;
  den = nsteps * den;
  double sum_t = 0.;
  double sum_msd = 0.;

    for (int i = 0; i < nsteps; i++) {
       sum_t = sum_t + t[i];
       sum_msd = sum_msd + MSD_avg[i];
   }
  num = num - sum_t*sum_msd;
  den = den - sum_t*sum_t;
   
  double D_exp = 0.25 * num/den;		   

   printf("Displacement al tempo t = %.2f : r_quadro = %.2f \n",t[nsteps-1], r_quadro[nsteps-1]);
   printf("MSD_avg al tempo t = %.2f, al tempo t = %.2f e al tempo t = %.2f: %.3f, %.3f, %.3f \n",t[int(nsteps/3)],t[int(2*nsteps/3)], t[nsteps-1], MSD_avg[int(nsteps/3)], MSD_avg[int(2*nsteps/3)], MSD_avg[nsteps-1]);
   printf("Coefficiente di diffusione teorico: D_theory = %.4f \n", D_theory(dt, a));
      printf("Coefficiente di diffusione sperimentale: D_exp = %.4f \n", D_exp);


const char *b = "data_brown.dat";
//qui provo a fare il file di output, anche se con dati fantasiosi
FILE *output_file = fopen(b, "w");
if (output_file == NULL) { // Check open
    printf("Error opening output file");
    return 1;
  }  //serve per il debugging
 // Write the results to the output file
  fprintf(output_file, "traj_id      time      x      y\n");
  for (int j = 0; j < ntraj; j++) {
       for (int i = 0; i < nsteps; i++) {
         fprintf(output_file, "%d      %.1f      %.1f      %.1f\n", j+1, t[i], x[j*nsteps+i], y[j*nsteps+i]);
   }
 }

  
 // fprintf(output_file, "The centroid of the points is at (%.2f, %.2f, %.2f)\n", centroid.x, centroid.y, centroid.z);

 fclose(output_file);






      
return 0;
}
