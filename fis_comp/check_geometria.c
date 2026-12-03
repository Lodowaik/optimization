//CHECK DELLA LIBRERIA GEOMETRIA
//
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#include "geometria.h" //devo includere solo il .h, non anche il .c

//Qui TESTO le funzioni che ho definito dentro geometria.h, che includo all'inizio del file.
//Reticolo bidimensionale, quadrato

int main() {
     int N = 5;
     double  x = 4;
     double  y = 0;
     int point_lexi = lexi(x, y, N);
     int *point_inv = inv_lexi(point_lexi, N);
     int lexi_dx = step(point_lexi, 0, 1, N);
     int lexi_sx = step(point_lexi, 0, -1, N);
     int lexi_up = step(point_lexi, 1, 1, N);
     int lexi_dn = step(point_lexi, 1, -1, N);
     printf("Indice lessicografico del punto di partenza: %d\n", point_lexi);
     printf("A sinistra: %d\n", lexi_sx);
     printf("A destra: %d\n", lexi_dx);
     printf("In alto: %d\n", lexi_up);
     printf("In basso: %d\n", lexi_dn);

     return 0;
}


