//Junkwon Won, Jean Rojas. G24
#include "Celda.h"

void iniciaCelda(tCelda& c, int v, tEstado estado) {
	c.valor = v;
	c.estado = estado;
}
void inicializaCelda(tCelda& c) {
	c.valor = 0;
	c.estado = VACIA;
}
int dame_valor(tCelda c) {
	return c.valor;
}
bool es_vacia(tCelda c) {
	return (c.estado == VACIA);
}
bool es_original(tCelda c) {
	return c.estado == ORIGINAL;
}
bool es_ocupada(tCelda c) {
	return c.estado == OCUPADA;
}
/*-----------------------------------------*/
void pon_valor(tCelda& c, int v) {
	c.valor = v;
	c.estado = OCUPADA;
}
void pon_vacia(tCelda& c) {
	c.estado = VACIA;
}
void pon_original(tCelda& c) {
	c.estado = ORIGINAL;
}
void pon_ocupada(tCelda& c) {
	c.estado = OCUPADA;
}
