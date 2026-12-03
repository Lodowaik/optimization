#include <stdio.h>
#include <math.h>

//Exercise 3: Mechanical Energy: simulating the motion of a point mass (m=1 kg) under the influence of gravity. The program should calculate and print the height (h), velocity(v), kinetic energy (K) and potential energy (U) as functions of time. Assume that the object starts from an initail height h0 = 100 m and with an initial velocity v0 = 10 m/s. Stop when the point touches the ground (embè)

//Funziona, ma dovrei snellire la stampa a schermo (renderla cioè simile a una tabella con entrate per l'altezza, la velocità ecc) e trovare il modo per cui anche per un tempo maggiore di quello che impiega ad arrivare a terra mi dia lo stesso l'altezza ecc corrispondente ai tempi in cui è ancora in volo (cioè devo far bloccare il programma al momento giusto, non interromperlo direttamente se h(t) è minore di zero)

         int h0 = 100;
         int v0 = 10;
         double g = 9.81;
         int m = 1;
         double delta_t = 0.1;

double h(double t){
        return h0 + v0 * t - 0.5 * 9.81 * pow(t, 2);
   }

double v(double t){
return  v0 - 9.81 * t;
   }

double K(double t){

return  0.5 * m * pow((v0-9.81*t), 2);
   }

double U(double t){
return   m * g * (h0 + v0 * t - 0.5 * 9.81 * pow(t, 2));
   }


int main() {  double t = 5;
	    if (t<0.0001) {printf("ERROR: t is negative!\n");}
                        else {printf("t is positive or equal to zero\n");};
    printf("DEBUG\n");
    printf("This program simulates the motion of a point mass under the influence of gravity.\n");
    if (h(t)<0.0001) {
		    printf("STOP: the point mass has arrived on the floor!\n"); }
                else {
    for (int i = 0;(delta_t * i) < t; i++) {
    printf("At time t = %f seconds, its height is %f m, its velocity is %f m/s, its kinetic energy is %f J, its potential energy is %f J\n", delta_t * i, h(delta_t * i), v(delta_t * i), K(delta_t * i), U(delta_t * i));
   }
     }
    return 0;
   }
