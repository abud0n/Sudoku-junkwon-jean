//Junkwon Won, Jean Rojas. G24
#include "Tablero.h"

void inicializaTablero(tTablero& t, int d) {
	t.dimension = d;
	for (int i = 0; i < d; i++) {
		for (int j = 0; j < d; j++) {
			pon_vacia(t.matriz[i][j]);
		}
	}
}
int dame_dimension(const tTablero &t) {
	return t.dimension;
}
tCelda dame_elem(const tTablero& t, int f, int c) {
	return t.matriz[f][c];
}

void pon_elemento(tTablero& t, int f, int c, tCelda celda) {
	t.matriz[f][c] = celda;
}

