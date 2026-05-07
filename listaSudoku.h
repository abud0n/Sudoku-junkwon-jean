//Junkwon Won, Jean Rojas. G24
#pragma once
#include "Sudoku.h"

const int MAX_LISTA = 2;

struct tListaSudokus {
    int cont;
    int capacidad;
    tSudoku** sudokus;
};

void inicializaLista(tListaSudokus& l);
void destruye_lista_Sudokus(tListaSudokus& l);
tSudoku dame_sudoku(const tListaSudokus& l, int i);
int  dame_num_elems(const tListaSudokus& l);
void insertar(tListaSudokus& l, const tSudoku& s);
void eliminar(tListaSudokus& l, int pos);
void mostrar_lista(const tListaSudokus& l);
