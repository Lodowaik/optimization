#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#include "geometria.h"

//Qui implemento le funzioni che ho definito dentro geometria.h, che includo all'inizio del file.
//Reticolo bidimensionale, quadrato
//questo file dovrà essere una LIBRERIA

int lexi(int x, int y, int N) //indice lessicografico corrispondente alla posizione (x,) nel reticolo, dove x e y sono le coordinate cartesiane di un generico punto
{
	return x + N*y;} 
	
int *inv_lexi_mio(int i, int N) 
{ int *v;
  v = malloc(2*sizeof(int));
 int x = i%N;
 int y = (i-x)/N;
 v[0]=x;
 v[1]=y;
 return v;
}

void inv_lexi(int i, int N, int *x, int *y)
{
    *x = i % N;
    *y = i / N;
}

int step_mio(int i, int mu, int s, int N) //i è l'indice lessicografico del punto di partenza, mu individua l'asse su cui mi sposto, s è +-1.
{int x, y;
inv_lexi(i, N, &x, &y);
int *point=malloc(2*sizeof(int));
point[0] = x; point[1] = y;
//int *point = inv_lexi(i, N);
int lexi_next; //indice lessicografico che individua il generico primo vicino
   if (mu == 0){
      if (point[0]!=0){  //se la coordinata x è diversa da zero
         lexi_next = lexi((point[0]+s)%N, point[1], N);}
      else {
	      if (s==-1){
         lexi_next = lexi(N-1, point[1], N);}
	      else{
	      lexi_next = lexi(1, point[1], N);}
      }
      }
   if (mu == 1){
      if (point[1]!=0){
          lexi_next = lexi(point[0], (point[1]+s)%N, N);}
      else {
	      if (s==-1){
      lexi_next = lexi(point[0], N-1, N);}
	      else{
		      lexi_next = lexi(point[0], 1, N);}
   }
   }
   return lexi_next;}
//vedere se c'è una formula o un modo per scrivere tutto ancora più compatto (es ciclo sulle direzioni 0,1)


int step(int i, int mu, int s, int N)
{
   // int *point = inv_lexi(i, N);
  //  int x = point[0];
//    int y = point[1];

        int x, y;
    inv_lexi(i, N, &x, &y);

    if (mu == 0){
        x = (x + s + N) % N;
    }
    else if (mu == 1){
        y = (y + s + N) % N;
    }

    return lexi(x, y, N);
}

