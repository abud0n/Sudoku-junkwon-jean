//Junkwon Won, Jean Rojas. G24
#ifndef tablero_h
#define tablero_h

#include "Celda.h"

const int DIM = 16;

struct tTablero {
	int dimension;
	tCelda matriz[DIM][DIM];
};

void inicializaTablero(tTablero& t, int d);
int dame_dimension(const tTablero &t);
tCelda dame_elem(const tTablero& t, int f, int c);
void pon_elemento(tTablero& t, int f, int c, tCelda celda);

#endif