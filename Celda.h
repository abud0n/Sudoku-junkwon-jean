//Junkwon Won, Jean Rojas. G24
#ifndef celda_h
#define celda_h

enum tEstado { ORIGINAL, OCUPADA, VACIA };

struct tCelda {
	int valor;
	tEstado estado;
};


void iniciaCelda(tCelda& c, int v, tEstado estado);
void inicializaCelda(tCelda& c);
int dame_valor(tCelda c);
bool es_vacia(tCelda c);
bool es_original(tCelda c);
bool es_ocupada(tCelda c);
void pon_valor(tCelda& c, int v);
void pon_vacia(tCelda& c);
void pon_original(tCelda& c);
void pon_ocupada(tCelda& c);

#endif
