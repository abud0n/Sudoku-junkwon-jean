//Junkwon Won, Jean Rojas. G24
#ifndef inputOutput_h
#define inputOutput_h
#include "Sudoku.h"



void mostrar_juego_consola(const tSudoku& s);
void pinta_numeros_columna(const tSudoku& s, int size);
void pinta_fila_submatriz(int fila, int col, int size, const tSudoku& s);
void pinta_separador_horizontal(int size);
void pinta_fila_matriz(int fila, const tSudoku& s);

#endif
 