#include <stdio.h>
#include <math.h>
#include <stdlib.h>



//Qui devo solamente definire le funzioni alla base della geometria del reticolo, senza specificare come funzionano. Quello sarà dentro geometria.c, in cui richiamo questo file header geometria.h e ne definisco le funzioni.

//Reticolo bidimensionale, quadrato
//questo file dovrà essere una LIBRERIA

#ifndef GEOMETRIA_H
#define GEOMETRIA_H

int lexi(int x, int y, int N); //indice lessicografico corrispondente alla posizione (x,) nel reticolo, dove x e y sono multipli del passo reticolare a
//int step_sx(int i); //indice lessicografico del primo vicino a sinistra del punto i
//i è a sua volte la coordinata di un certo punto del reticolo in termini lessicografici
//int step_dx(int i); //indice lessicografico del primo vicino a destra del punto i
//int step_up(int i); //...in alto rispetto al punto i
//int step_dn(int i); //...in basso rispetto al punto i
//IN REALTA' POSSO DEFINIRE UN'UNICA FUNZIONE PER OGNI POSSIBILE SPOSTAMENTO, e ha più senso dato che qui ho due dimensioni e quindi solo 4 spostamenti possibili ma se ne ho N si piange. Quindi ridefinisco tutto:
int step_mio(int i, int mu, int s, int N); //i è l'indice lessicografico del punto di partenza, mu individua l'asse su cui mi sposto, s è +-1.
int step(int i, int mu, int s, int N);				       
//int inv_lexi(int i, int N)[2] //funzione inversa che mi consente di passare dall'indice lessicografico alle coordinate cartesiane del punto. Voglio che mi restituisca un vettore in cui l'elemento 0 è x, l'elemento 1 è y
int *inv_lexi_mio(int i, int N); //devo definire l'array che mi contiene le coordinate cartesiane del punto in allocazione dinamica, perché con quella statica non posso scriverlo come "funzione di"
void inv_lexi(int i, int N, int *x, int *y);

#endif


