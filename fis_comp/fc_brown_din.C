#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

//Moto browniano in allocazione dinamica

int nsteps = 1000;
int ntraj = 300;

double a = 1.0;
int dt = 1;
double D_theory = 0.25*a*a/dt;



int main(){ 
printf("Sto utilizzando nsteps = %d, ntraj = %d, passo a = %.2f, delta_t = %d\n", nsteps, ntraj, a, dt);
printf("Coefficiente di diffusione teorico: %.2f\n", D_theory);

 int *t;
    t =(int *) malloc(nsteps * sizeof(int));  // allocate s integers on the heap
    t[0] = 0; 
    for (int i = 0; i < nsteps; i++){
	    t[i] = i*dt;
	   // printf ("t[i] = %d\n", t[i]);
	   }
    int ntot = nsteps*ntraj;
    double *x;
    x = (double*) malloc(ntot * sizeof(double));
    x[0] = 0.0;
    
    double *y;
    y = (double*) malloc(ntot * sizeof(double));
    y[0] = 0.0;
    
    double *msd_avg;
    msd_avg = (double*) malloc(nsteps * sizeof(double));
    msd_avg[0] = 0.0;
    
      for (int i = 0; i < nsteps; i++){
	      msd_avg[i] = 0.0;}
      for (int j = 0; j < ntraj; j++){
              x[j*nsteps] = 0.0;
              y[j*nsteps] = 0.0; }

      for (int j = 0; j < ntraj; j++){
	     // x[j*nsteps] = 0.0;
	     // y[j*nsteps] = 0.0;
	      for (int i = 0; i < (nsteps-1); i++) {  //IMPORTANTE QUI bisogna mettere i minore di nsteps-1, se metto i < nsteps mi calcola anche x[(ntraj-1)*nsteps+(nsteps-1)+1] cioè x[ntraj*nsteps] che non esiste
		     double r = (double) rand() / RAND_MAX;
                    if (r<0.25){     //meglio evitare di mettere limiti negativi tipo -1<r<0.25 perché C fa ragionamenti strani
			    x[j*nsteps+i+1] = x[j*nsteps+i] + a;
		            y[j*nsteps+i+1] = y[j*nsteps+i];}
                    else if (r<0.5){
			    x[j*nsteps+i+1] = x[j*nsteps+i];
			    y[j*nsteps+i+1] = y[j*nsteps+i]+a; }
		    else if (r<0.75) {
			    x[j*nsteps+i+1] = x[j*nsteps+i] - a;
			    y[j*nsteps+i+1] = y[j*nsteps+i];}
		    else   {  x[j*nsteps+i+1] = x[j*nsteps+i];
                            y[j*nsteps+i+1] = y[j*nsteps+i] - a;}
		   // else {printf("Hello\n");}
		    

                     }  
      }
    
    double D_exp = 0.0;
    
   for (int j = 102;  j < 105; j++){ for (int i = 0; i < 10; i++){
           printf("posizione della particella %d al tempo t = %d: x = %.2f, y = %.2f\n", j+1, t[i], x[j*nsteps+i], y[j*nsteps+i]);

            }}

    for (int i = 0; i < nsteps; i++){
	    for (int j = 0; j < ntraj; j++){
		   msd_avg[i] += pow(x[j*nsteps+i], 2) + pow(y[j*nsteps+i], 2);}  
	   
	    msd_avg[i] = msd_avg[i]/(double)ntraj;
    }

    double num = 0.0, den = 0.0, slope;
    for (int i = 1; i < nsteps; i++) { /* skip t=0 */
        num += t[i] * msd_avg[i];
        den += t[i] * t[i];
    }

    slope = num / den;
    D_exp = slope/4.0;  

 // printf("Displacement al tempo t = %.2f : r_quadro = %.2f \n",t[nsteps-1], r_quadro[nsteps-1]);
   printf("MSD_avg al tempo t = %d, al tempo t = %d e al tempo t = %d: %.4f, %.4f, %.4f \n",t[int(nsteps/3)],t[int(2*nsteps/3)], t[nsteps-1], msd_avg[int(nsteps/3)], msd_avg[int(2*nsteps/3)], msd_avg[nsteps-1]);
    
   printf("Estimated diffusion coefficient: %.4f\n", D_exp); 
    return 0;
}


