//Junkwon Won, Jean Rojas. G24
#include "Sudoku.h"
#include "Tablero.h"
#include "checkML.h"
#include <fstream>
#include <iostream>
#include <cmath>

// Declaraciones privadas (no van en el .h)
void annade_celdas_afectadas(tSudoku& s, int f, int c, int v);
void elimina_celdas_afectadas(tSudoku& s, int f, int c, int v);
bool celda_bloqueada(tSudoku& s, int f, int c);


void inicializaSudoku(tSudoku& s, int d) {
    inicializaTablero(s.tablero, d);
    s.cont_numeros = 0;
    s.celdas_bloqueadas.cont = 0;
    s.valores_celda.dimension = d;

    for (int i = 0; i < d; i++) {
        for (int j = 0; j < d; j++) {
            for (int k = 0; k < d; k++) {
                s.valores_celda.valores[i][j][k].celdas_que_afectan = 0;
                s.valores_celda.valores[i][j][k].posible = true;
            }
        }
    }
}


void annade_celdas_afectadas(tSudoku& s, int f, int c, int v) {
    int idx = v - 1; 
    int d = dame_dimension(s);

    for (int i = 0; i < d; i++) {
        if (i != f) {
            s.valores_celda.valores[i][c][idx].celdas_que_afectan++;
            s.valores_celda.valores[i][c][idx].posible =
                (s.valores_celda.valores[i][c][idx].celdas_que_afectan == 0);
        }
    }

    // Recorrer la fila (todas las columnas excepto la propia)
    for (int j = 0; j < d; j++) {
        if (j != c) {
            s.valores_celda.valores[f][j][idx].celdas_que_afectan++;
            s.valores_celda.valores[f][j][idx].posible =
                (s.valores_celda.valores[f][j][idx].celdas_que_afectan == 0);
        }
    }

    // Recorrer la submatriz (excluyendo la celda propia)
    int num = (int)sqrt((double)d);
    int inicio_i = f - (f % num);
    int inicio_j = c - (c % num);
    for (int i = inicio_i; i < inicio_i + num; i++) {
        for (int j = inicio_j; j < inicio_j + num; j++) {
            if (i != f || j != c) {
                s.valores_celda.valores[i][j][idx].celdas_que_afectan++;
                s.valores_celda.valores[i][j][idx].posible =
                    (s.valores_celda.valores[i][j][idx].celdas_que_afectan == 0);
            }
        }
    }
}


void elimina_celdas_afectadas(tSudoku& s, int f, int c, int v) {
    int idx = v - 1;
    int d = dame_dimension(s);

    for (int i = 0; i < d; i++) {
        if (i != f) {
            s.valores_celda.valores[i][c][idx].celdas_que_afectan--;
            s.valores_celda.valores[i][c][idx].posible =
                (s.valores_celda.valores[i][c][idx].celdas_que_afectan == 0);
        }
    }

    for (int j = 0; j < d; j++) {
        if (j != c) {
            s.valores_celda.valores[f][j][idx].celdas_que_afectan--;
            s.valores_celda.valores[f][j][idx].posible =
                (s.valores_celda.valores[f][j][idx].celdas_que_afectan == 0);
        }
    }

    int num = (int)sqrt((double)d);
    int inicio_i = f - (f % num);
    int inicio_j = c - (c % num);
    for (int i = inicio_i; i < inicio_i + num; i++) {
        for (int j = inicio_j; j < inicio_j + num; j++) {
            if (i != f || j != c) {
                s.valores_celda.valores[i][j][idx].celdas_que_afectan--;
                s.valores_celda.valores[i][j][idx].posible =
                    (s.valores_celda.valores[i][j][idx].celdas_que_afectan == 0);
            }
        }
    }
}


void cargaSudoku(std::ifstream& archivo, tSudoku& s) {
    int d, v;
    archivo >> d;
    inicializaSudoku(s, d);

    for (int i = 0; i < d; i++) {
        for (int j = 0; j < d; j++) {
            archivo >> v;
            tCelda celda;
            inicializaCelda(celda);
            if (v == 0) {
                pon_vacia(celda);
            } else {
                pon_valor(celda, v);
                pon_original(celda);
                s.cont_numeros++;
                annade_celdas_afectadas(s, i, j, v);
            }
            pon_elemento(s.tablero, i, j, celda);
        }
    }
}


int dame_dimension(const tSudoku& s) {
    return s.tablero.dimension;
}

tCelda dame_celda_tCelda(const tSudoku& s, int f, int c) {
    return dame_elem(s.tablero, f, c);
}

bool terminado(const tSudoku& s) {
    int d = dame_dimension(s);
    return s.cont_numeros == d * d;
}

bool bloqueados(const tSudoku& s) {
    return s.celdas_bloqueadas.cont == 0;
}

int dame_num_celdas_bloqueadas(const tSudoku& s) {
    return s.celdas_bloqueadas.cont;
}

void dame_celda_bloqueada(const tSudoku& s, int p, int& f, int& c) {
    if (p >= 0 && p < s.celdas_bloqueadas.cont) {
        f = s.celdas_bloqueadas.bloqueadas[p].fila;
        c = s.celdas_bloqueadas.bloqueadas[p].columna;
    }
}

bool es_valor_posible(const tSudoku& s, int f, int c, int v) {
    int d = dame_dimension(s);
    if (v <= 0 || v > d)
        return false;
    if (!es_vacia(dame_elem(s.tablero, f, c)))
        return false;

    // Comprobar fila
    for (int j = 0; j < d; j++) {
        if (dame_valor(dame_elem(s.tablero, f, j)) == v)
            return false;
    }

    // Comprobar columna
    for (int i = 0; i < d; i++) {
        if (dame_valor(dame_elem(s.tablero, i, c)) == v)
            return false;
    }

    // Comprobar submatriz
    int num = (int)sqrt((double)d);
    int inicio_i = f - (f % num);
    int inicio_j = c - (c % num);
    for (int i = inicio_i; i < inicio_i + num; i++) {
        for (int j = inicio_j; j < inicio_j + num; j++) {
            if (dame_valor(dame_elem(s.tablero, i, j)) == v)
                return false;
        }
    }

    return true;
}

bool pon_valor(tSudoku& s, int f, int c, int v) {
    if (!es_valor_posible(s, f, c, v)) {
        std::cout << "No se puede poner el valor en esa casilla\n";
        return false;
    }
    tCelda celda = dame_celda_tCelda(s, f, c);
    pon_valor(celda, v);
    pon_ocupada(celda);
    pon_elemento(s.tablero, f, c, celda);
    s.cont_numeros++;
    annade_celdas_afectadas(s, f, c, v);
    detectar_bloqueadas(s);
    return true;
}

bool quita_valor(tSudoku& s, int f, int c) {
    if (!es_ocupada(dame_celda_tCelda(s, f, c)))
        return false;
    int v = dame_valor(dame_celda_tCelda(s, f, c));
    tCelda celda;
    inicializaCelda(celda);
    pon_elemento(s.tablero, f, c, celda);
    elimina_celdas_afectadas(s, f, c, v);
    s.cont_numeros--;
    detectar_bloqueadas(s);
    return true;
}

void reset(tSudoku& s) {
    int d = dame_dimension(s);

    for (int i = 0; i < d; i++) {
        for (int j = 0; j < d; j++) {
            if (es_ocupada(dame_celda_tCelda(s, i, j))) {
                tCelda vacia;
                inicializaCelda(vacia);
                pon_elemento(s.tablero, i, j, vacia);
                s.cont_numeros--;
            }
        }
    }

    for (int i = 0; i < d; i++) {
        for (int j = 0; j < d; j++) {
            for (int k = 0; k < d; k++) {
                s.valores_celda.valores[i][j][k].celdas_que_afectan = 0;
                s.valores_celda.valores[i][j][k].posible = true;
            }
        }
    }

    for (int i = 0; i < d; i++) {
        for (int j = 0; j < d; j++) {
            if (es_original(dame_celda_tCelda(s, i, j))) {
                annade_celdas_afectadas(s, i, j,
                    dame_valor(dame_celda_tCelda(s, i, j)));
            }
        }
    }
    s.celdas_bloqueadas.cont = 0;
}

int cuantos_valores_posibles_pair(const tSudoku& s, int f, int c, int& v) {
    int res = 0;
    v = 0;
    if (!es_vacia(dame_celda_tCelda(s, f, c)))
        return 0;
    for (int i = 1; i <= dame_dimension(s); i++) {
        if (es_valor_posible(s, f, c, i)) {
            v = i;
            res++;
        }
    }
    return res;
}

void pon_valores_posibles(tSudoku& s) {
        for (int i = 0; i < dame_dimension(s); i++) {
            for (int j = 0; j < dame_dimension(s); j++) {
                int v = 0;
                if (cuantos_valores_posibles_pair(s, i, j, v) == 1) {
                    pon_valor(s, i, j, v);
                    
                }
            }
        }
    
}

bool celda_bloqueada(tSudoku& s, int f, int c) {
    if (!es_vacia(dame_celda_tCelda(s, f, c)))
        return false;
    for (int v = 1; v <= dame_dimension(s); v++) {
        if (es_valor_posible(s, f, c, v))
            return false;
    }
    return true;
}

void detectar_bloqueadas(tSudoku& s) {
    s.celdas_bloqueadas.cont = 0;
    for (int i = 0; i < dame_dimension(s); i++) {
        for (int j = 0; j < dame_dimension(s); j++) {
            if (celda_bloqueada(s, i, j)) {
                int pos = s.celdas_bloqueadas.cont;
                s.celdas_bloqueadas.bloqueadas[pos].fila = i;
                s.celdas_bloqueadas.bloqueadas[pos].columna = j;
                s.celdas_bloqueadas.cont++;
            }
        }
    }
}

bool hay_celda_bloqueada(tSudoku& s, int& fila, int& col) {
    for (int i = 0; i < dame_dimension(s); i++) {
        for (int j = 0; j < dame_dimension(s); j++) {
            if (celda_bloqueada(s, i, j)) {
                fila = i;
                col = j;
                return true;
            }
        }
    }
    return false;
}

void mostrar_bloqueo(int f, int c) {
    std::cout << "Sudoku bloqueado.....Las casillas bloqueadas son: ("
              << f + 1 << ", " << c + 1 << ")\n";
}

int cuantos_posibles_valores(const tSudoku& s, int i, int j) {
    int n = 0;
    for (int k = 0; k < dame_dimension(s); k++) {
        if (s.valores_celda.valores[i][j][k].posible)
            n++;
    }
    return n;
}

void numero_posibles_valores(const tSudoku& s, tArr_posibles& array) {
    int d = dame_dimension(s);
    for (int i = 0; i < DIM; i++)
        array[i] = 0;

    for (int i = 0; i < d; i++) {
        for (int j = 0; j < d; j++) {
            if (es_vacia(dame_celda_tCelda(s, i, j))) {
                int cnt = 0;
                for (int v = 1; v <= d; v++) {
                    if (es_valor_posible(s, i, j, v))
                        cnt++;
                }
                array[cnt]++;
            }
        }
    }
}


//-----------------------------------
//parte opcional

int numceldas(const tSudoku& t) {
    int n = 0;
    int d = dame_dimension(t);
    for (int i = 0; i < d; i++)
        for (int j = 0; j < d; j++)
            if (es_vacia(dame_celda_tCelda(t, i, j)))
                n++;
    return n;
}

int retorna_valores_posibles(const tSudoku &s, int fil, int col, int &v) {
    int res = 0;
    for (int i = 0; i < dame_dimension(s); i++) {
        if (es_valor_posible(s, fil, col, i)) {
            res++;
            v = i;
        }

    }
    return res;
}

/*
bool resolver_sudoku_aux(tSudoku& s, int fila, int columna) {
    if (fila == dame_dimension(s) - 1 && columna == dame_dimension(s) - 1) { // caso base
        
        int v;
        if (retorna_valores_posibles(s, fila, columna, v) == 1) {
            pon_valor(s, fila, columna, v);
            return true;
        }
        else return false;

    }

    if (not es_vacia(dame_celda_tCelda(s, fila, columna))) {// si la celda es original pasa a la siguiente
        if (fila == dame_dimension(s) - 1)//si esta en la final de la fila pasa a la siguiente columna
            return resolver_sudoku_aux(s, 0, columna + 1);
        else
            return resolver_sudoku_aux(s, fila + 1, columna); //siguiente fila
    }
    else if (es_vacia(dame_celda_tCelda(s, fila, columna))) {
        if (fila == dame_dimension(s) - 1) {
            for (int i = 0; i < dame_dimension(s); i++) {

            }

        }
    }
    
}*/