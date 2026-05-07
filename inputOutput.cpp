//Junkwon Won, Jean Rojas. G24
#include "inputOutput.h"
#include "colors.h"
#include <cmath>
#include <iostream>
#include "Tablero.h"


const int BARRA_HORIZONTAL = 196;
const int CRUZ = 197;
const int BARRA_VERTICAL = 179;
const int ANCHO_CELDA = 3;
const int BLANCO = 250;

void pinta_numeros_columna(const tSudoku& s, int size) {
    std::cout << "   ";
    for (int c = 1; c <= dame_dimension(s); c++) {
        std::cout << " " << c << " ";
        if (c % size == 0) 
            std::cout << " ";
    }
    std::cout << std::endl;
}

void pinta_fila_submatriz(int fila, int col, int size, const tSudoku& s) {
    for (int n = 0; n < size; n++) {
        std::cout << " ";
        tCelda celda = dame_elem(s.tablero, fila, col);
        if (es_vacia(celda))
            std::cout << char(BLANCO);
        else {
            if (es_original(celda))
                std::cout << ORANGE;
            else
                std::cout << LGREEN;
            std::cout << dame_valor(celda) << RESET;
        }
        std::cout << " ";
        col++;
    }

}

void pinta_separador_horizontal(int size) {  
    std::cout <<  "  " << char(CRUZ);
    for (int i = 0; i < size; i++) {
        int hasta = ANCHO_CELDA * size;
        for (int i = 0; i < hasta; i++) 
            std::cout << char(BARRA_HORIZONTAL);
        std::cout << char(CRUZ);
    }
    std::cout << std::endl;
}

void pinta_fila_matriz(int fila, const tSudoku& s) {
    int size = (int)sqrt(dame_dimension(s));
    std::cout << fila + 1 << " ";
    std::cout << char(BARRA_VERTICAL);
    int col = 0;
    for (int ns = 0; ns < size; ns++) {
        pinta_fila_submatriz(fila, col, size, s);
        col = col + size;
        std::cout <<  char(BARRA_VERTICAL);
    }
    std::cout << std::endl;
}

void mostrar_juego_consola(const tSudoku& s) {
    int size = (int)sqrt(dame_dimension(s));
    std::cout << std::endl;
    pinta_numeros_columna(s,size);
    pinta_separador_horizontal(size);
    for (int f = 0; f < dame_dimension(s); f++) {
        pinta_fila_matriz(f, s);
        if ((f+1) % size==0) 
            pinta_separador_horizontal(3);
    }
    std::cout << std::endl;
}