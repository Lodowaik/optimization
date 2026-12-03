#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

//Brownian motion
//per nsteps=20 e ntraj=1000 ottengo il risultato D_exp = 0.0066 (finora il migliore, gli altri sfaciolano), che comunque non è proprio vicinissmo a D_theory = 0.0025 se proprio vogliamo essere puntigliose vez
//sotto quello 0.0066 non riesco ad andare
//per nsteps = 200 e ntraj = 10000 mi dà segmentation fault (aka troppa roba nella stack memory) -> devo lavorare in heap se voglio usare numeri del genere, o almeno devo provare a ottimizzare il codice
//
         int nsteps = 10000;  //number of time steps per trajectory
         int ntraj = 10000; // number of independent trajectories (=particles): for ntraj>1, forse ha più senso fare un array e quindi un array di array (quando andremo a visualizzare la simulazione del moto in 2D, lo faremo per una singola particella tanto, giusto?)
//oppure potrei usare un solo vettore lunghissimo di lunghezza multipla di nsteps e rimettere a zero le posizioni x e y ogni nsteps         
	
//obv tutta sta roba può sicuramente essere ottimizzata visto che ho il sospetto di star calcolando più volte le stesse cose. btw per ora mi basta che funzioni
//
	 double a = 1.0; //step lenght
         double dt = 0.01; //time step
double D_theory(double dt, double a){
        return 0.25 * pow(a, 2)/dt;
   }




int main() {  double t[nsteps];  //time vector, from 0 to (nsteps-1)*dt
	     // double MSD_avg[nsteps?]; //ensemble-averaged mean square displacement
	      double r_quadro[nsteps*ntraj]={0}; // Array initialized to {0, ..., 0}, representing r_quadro ad ogni time step and for every particle
              double MSD_sum[nsteps]={0};	 // Array initialized to {0, ..., 0}, representing la somma su tutte le traiettorie (=particelle) di rquadro per ogni tempo t
	      double MSD_avg[nsteps]={0};        // Array initialized to {0, ..., 0}, representing la media su tutte le traiettorie (=particelle) di rquadro per ogni tempo t
	      double x[nsteps*ntraj]={0}; // Array initialized to {0, ..., 0}, representing x position
	      double y[nsteps*ntraj]={0}; // Array initialized to {0, ..., 0}, representing y position;
            //  double rqmt = 0.; //<r(t)^2>
           
	      if (ntraj>0.01) {printf("1: Fin qui ok!\n");}
	
	    for (int i = 0; i < nsteps; i++) {
        t[i] = i * dt;}

	    if (t[5]>0.001) {printf("2: Fin qui ok!\n");}
            
	    for (int j = 0; j < ntraj; j++) {
              
	    for (int i = 0; i < nsteps; i++)  {
    
	       
	
		    //random number generator: questa è la versione riproducibile e con un seed ignoto
  //  srand(time(NULL) ^ getpid());
	//	    double r;
    double r =(double) rand() /(double)RAND_MAX ;   // random number in [0, 1)
  // srand48(time(NULL));
//double r = drand48(); 
//		    printf("%.2f\n", r);
      
		    //random number generator: questa è la versione con un seed variabile e dato dal tempo cioè dal momento in cui si lancia il programma. Non è riproducibile aka non dovrebbe dare problemi di autocorrelazione ecc
	   //       srand(time(NULL)); 
         //         double r = rand()%1;
  
       // int g = RAND_MAX;
       // double r = 0.0;   //random value
       // srand((int)time(NULL));
    	//r = rand() / (double)(RAND_MAX);  // Get a random value
 			
 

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

	
 //  printf("Posizione della particella %d al tempo %.2f: x = %.2f, y = %.2f\n", j+1,  t[i], x[j*nsteps+i], y[j*nsteps+i]);    
//per ora silenzio il print perché sennò mi esce uno sbrago di righe a schermo
//  printf("random number = %.2f", r);

//mo devo calcolarmi l'r quadro di displacement
// r_quadro[j*nsteps+i] = pow(x[j*nsteps+i], 2) + pow(y[j*nsteps+i], 2);
 
	   // MSD_sum[i] = MSD_sum[i] + r_quadro[j*nsteps+i];
	   // MSD_avg[i] = MSD_sum[i]/ntraj;
	    
	     }
	    
	    }
   
   
   double num = 0.; //numeratore di D_exp
   double den = 0.; //denominatore di D_exp
   for (int i = 0; i < nsteps; i++) {
	  for (int j = 0; j < ntraj; j++){ 
          r_quadro[j*nsteps+i] = pow(x[j*nsteps+i], 2) + pow(y[j*nsteps+i], 2);
	  MSD_sum[i] = MSD_sum[i] + r_quadro[j*nsteps+i]; }

	    MSD_avg[i] = MSD_sum[i]/(double)ntraj;
 
	   num = num + t[i]*MSD_avg[i];
           den = den + t[i]*t[i];
   } 
   double D_exp = 0.25 * num/den;		   

   printf("Displacement al tempo t = %.2f : r_quadro = %.2f \n",t[nsteps-1], r_quadro[nsteps-1]);
   printf("MSD_avg al tempo t = %.2f, al tempo t = %.2f e al tempo t = %.2f: %.3f, %.3f, %.3f \n",t[int(nsteps/3)],t[int(2*nsteps/3)], t[nsteps-1], MSD_avg[int(nsteps/3)], MSD_avg[int(2*nsteps/3)], MSD_avg[nsteps-1]);
   printf("Coefficiente di diffusione teorico: D_theory = %.4f \n", D_theory(dt, a));
      printf("Coefficiente di diffusione sperimentale: D_exp = %.4f \n", D_exp);
return 0;
}

