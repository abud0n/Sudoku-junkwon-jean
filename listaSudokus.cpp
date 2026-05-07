//Junkwon Won, Jean Rojas. G24
#include "listaSudoku.h"
#include "Sudoku.h"
#include "checkML.h"
#include <iostream>
#include <fstream>
#include <string>


bool operator<(const tSudoku& s1, const tSudoku& s2) {
    int n1 = numceldas(s1);
    int n2 = numceldas(s2);
    if (n1 != n2)
        return n1 < n2;

    tArr_posibles a1 = {}, a2 = {};
    numero_posibles_valores(s1, a1);
    numero_posibles_valores(s2, a2);

    int d = dame_dimension(s1);
    for (int k = 1; k <= d; k++) {
        if (a1[k] != a2[k])
            return a1[k] > a2[k]; 
    }
    return false; // son iguales en dificultad
}

bool operator>(const tSudoku& s1, const tSudoku& s2) {
    return s2 < s1;
}

bool operator==(const tSudoku& s1, const tSudoku& s2) {
    if (numceldas(s1) != numceldas(s2))
        return false;
    tArr_posibles a1 = {}, a2 = {};
    numero_posibles_valores(s1, a1);
    numero_posibles_valores(s2, a2);
    int d = dame_dimension(s1);
    for (int k = 1; k <= d; k++) {
        if (a1[k] != a2[k])
            return false;
    }
    return true;
}



void inicializaLista(tListaSudokus& l) {
    l.capacidad = MAX_LISTA;
    l.cont = 0;
    l.sudokus = new tSudoku*[MAX_LISTA]; 
}



void destruye_lista_Sudokus(tListaSudokus& l) {
    for (int i = 0; i < l.cont; i++) {
        delete l.sudokus[i];
        l.sudokus[i] = nullptr;
    }
    delete[] l.sudokus;
    l.sudokus = nullptr;
    l.cont = 0;
    l.capacidad = 0;
}



tSudoku dame_sudoku(const tListaSudokus& l, int i) {
    return *l.sudokus[i];
}

int dame_num_elems(const tListaSudokus& l) {
    return l.cont;
}

void insertar(tListaSudokus& l, const tSudoku& s) {
    
    if (l.cont == l.capacidad) {
        int cap_vieja = l.capacidad;   
        int cap_nueva = cap_vieja * 2;
        tSudoku** nuevo = new tSudoku*[cap_nueva];
        for (int i = 0; i < cap_vieja; i++) 
            nuevo[i] = l.sudokus[i];
        delete[] l.sudokus;
        l.sudokus = nuevo;
        l.capacidad = cap_nueva;
    }

    int pos = 0;
    while (pos < l.cont && !(s < *l.sudokus[pos]))
        pos++;

    for (int i = l.cont; i > pos; i--)
        l.sudokus[i] = l.sudokus[i - 1];

    l.sudokus[pos] = new tSudoku(s);
    l.cont++;
}

void eliminar(tListaSudokus& l, int pos) {
    if (pos < 0 || pos >= l.cont)
        return;

    delete l.sudokus[pos];

    for (int i = pos; i < l.cont - 1; i++)
        l.sudokus[i] = l.sudokus[i + 1];

    l.sudokus[l.cont - 1] = nullptr;
    l.cont--;
}

void mostrar_lista(const tListaSudokus& l) {
    for (int i = 0; i < l.cont; i++) {
        int d = dame_dimension(*l.sudokus[i]);
        std::cout << "Sudoku con " << numceldas(*l.sudokus[i])
                  << " casillas vacias:" << std::endl;
        tArr_posibles arr;
        numero_posibles_valores(*l.sudokus[i], arr);
        for (int j = 1; j <= d; j++) {
            std::cout << "  celdas con " << j << " valores posibles: "
                      << arr[j] << std::endl;
        }
    }
}
