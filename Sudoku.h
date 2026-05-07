//Junkwon Won, Jean Rojas. G24
#ifndef sudoku_h
#define sudoku_h
#include <fstream>
#include <iostream>
#include "Tablero.h"

struct tPosicion {
    int fila, columna;
};

struct tBloqueos {
    int cont;
    tPosicion bloqueadas[DIM * DIM];
};

struct tValor {
    bool posible;
    int celdas_que_afectan;
};

struct tValores {
    int dimension;
    tValor valores[DIM][DIM][DIM];
};

struct tSudoku {
    tTablero tablero;
    int cont_numeros;
    tBloqueos celdas_bloqueadas;
    tValores valores_celda;
};

typedef int tArr_posibles[DIM];
typedef int arrValores[DIM];

// Inicializacion
void inicializaSudoku(tSudoku& s, int d);
void cargaSudoku(std::ifstream& archivo, tSudoku& s);

// Consulta
int  dame_dimension(const tSudoku& s);
tCelda dame_celda_tCelda(const tSudoku& s, int f, int c);
bool terminado(const tSudoku& s);
bool bloqueados(const tSudoku& s);
int  dame_num_celdas_bloqueadas(const tSudoku& s);
void dame_celda_bloqueada(const tSudoku& s, int p, int& f, int& c);
bool es_valor_posible(const tSudoku& s, int f, int c, int v);
int  cuantos_valores_posibles_pair(const tSudoku& s, int f, int c, int& v);
int  numceldas(const tSudoku& t);
// array[k] = numero de celdas vacias con exactamente k valores posibles
// (tArr_posibles y arrValores son el mismo tipo int[DIM], una sola funcion)
void numero_posibles_valores(const tSudoku& s, tArr_posibles& array);

// Modificacion
bool pon_valor(tSudoku& s, int f, int c, int v);
bool quita_valor(tSudoku& s, int f, int c);
void reset(tSudoku& s);
void pon_valores_posibles(tSudoku& s);

// Bloqueos
void detectar_bloqueadas(tSudoku& s);
bool hay_celda_bloqueada(tSudoku& s, int& fila, int& col);
void mostrar_bloqueo(int f, int c);

// Operadores de comparacion (usados en ListaSudokus)
bool operator>(const tSudoku& s1, const tSudoku& s2);
bool operator<(const tSudoku& s1, const tSudoku& s2);
bool operator==(const tSudoku& s1, const tSudoku& s2);

#endif
