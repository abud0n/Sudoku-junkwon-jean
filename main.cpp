//Junkwon Won, Jean Rojas. G24
#include "Tablero.h"
#include "Sudoku.h"
#include "inputOutput.h"
#include "listaSudoku.h"
#include "checkML.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

bool jugar(tSudoku& s) {
    int n = 0, i, j, v;
    mostrar_juego_consola(s);

    do {
        if (terminado(s)) {
            cout << "\nSudoku completado\n";
            return false; // completado, no abandonado
        }

        cout << "\n 1.- Poner valor\n"
             << " 2.- Quitar valor\n"
             << " 3.- Reset\n"
             << " 4.- Posibles valores de una celda vacia\n"
             << " 5.- Autocompletar celdas con valor unico\n"
             << " 6.- Salir\n"
             << "Elige una opcion: ";
        cin >> n;
        cout << endl;

        switch (n) {
        case 1:
            cout << "Fila (1-" << dame_dimension(s) << "): ";
            cin >> i;
            cout << "Columna (1-" << dame_dimension(s) << "): ";
            cin >> j;
            cout << "Valor (1-" << dame_dimension(s) << "): ";
            cin >> v;
            pon_valor(s, i - 1, j - 1, v);
            break;

        case 2:
            cout << "Fila (1-" << dame_dimension(s) << "): ";
            cin >> i;
            cout << "Columna (1-" << dame_dimension(s) << "): ";
            cin >> j;
            if (!quita_valor(s, i - 1, j - 1))
                cout << "No se puede quitar ese valor (celda vacia u original).\n";
            break;

        case 3:
            reset(s);
            cout << "Sudoku reiniciado.\n";
            break;

        case 4:
            cout << "Fila (1-" << dame_dimension(s) << "): ";
            cin >> i;
            cout << "Columna (1-" << dame_dimension(s) << "): ";
            cin >> j;
            if (!es_vacia(dame_celda_tCelda(s, i - 1, j - 1))) {
                cout << "La celda no esta vacia.\n";
            } else {
                cout << "Valores posibles para (" << i << "," << j << "): ";
                for (int f = 1; f <= dame_dimension(s); f++) {
                    if (es_valor_posible(s, i - 1, j - 1, f))
                        cout << "{ " << setw(2) << f << " }";
                }
                cout << endl;
            }
            break;

        case 5:
            pon_valores_posibles(s);
            break;

        case 6:
            break;
        }
        if (n == 1 || n == 2 || n == 3 || n == 5) {
            int bf, bc;
            if (hay_celda_bloqueada(s, bf, bc))
                mostrar_bloqueo(bf, bc);
            mostrar_juego_consola(s);
        }

    } while (n != 6);

    return !terminado(s);
}

bool cargar_lista_sudokus_nuevos(const string& nombre_fichero, tListaSudokus& ls) {
    ifstream f(nombre_fichero);
    if (!f.is_open())
        return false;

    int num;
    f >> num;

    for (int i = 0; i < num; i++) {
        string nombre_sudoku;
        f >> nombre_sudoku;

        ifstream fs(nombre_sudoku);
        if (!fs.is_open()) {
            cerr << "No se pudo abrir " << nombre_sudoku << endl;
            
        }
        else {
            tSudoku s;
            cargaSudoku(fs, s);
            fs.close();
            insertar(ls, s);
        }
    }

    f.close();
    return true;
}

bool cargar_lista_sudokus_comenzados(const string& nombre_fichero, tListaSudokus& ls) {
    ifstream f(nombre_fichero);
    if (!f.is_open())
        return false;

    int num;
    f >> num;

    for (int i = 0; i < num; i++) {
        tSudoku s;
        cargaSudoku(f, s);
        int fila;
        while (f >> fila && fila != -1) {
            int col, val;
            f >> col >> val;
            pon_valor(s, fila, col, val);
        }

        insertar(ls, s);
    }

    f.close();
    return true;
}

void guardar_lista_sudokus_comenzados(const string& nombre_fichero, const tListaSudokus& ls) {
    ofstream f(nombre_fichero);
    if (!f.is_open()) {
        cerr << "No se pudo abrir " << nombre_fichero << " para escribir.\n";
        return;
    }

    f << ls.cont << "\n";

    for (int ind = 0; ind < ls.cont; ind++) {
        const tSudoku& s = *ls.sudokus[ind];
        int d = dame_dimension(s);

        f << d << "\n";
        for (int i = 0; i < d; i++) {
            for (int j = 0; j < d; j++) {
                tCelda c = dame_celda_tCelda(s, i, j);
                if (es_original(c))
                    f << dame_valor(c);
                else
                    f << 0;
                if (j < d - 1) f << " ";
            }
            f << "\n";
        }

        for (int i = 0; i < d; i++) {
            for (int j = 0; j < d; j++) {
                tCelda c = dame_celda_tCelda(s, i, j);
                if (es_ocupada(c))
                    f << i << " " << j << " " << dame_valor(c) << "\n";
            }
        }

        f << -1 << "\n"; 
    }

    f.close();
}


int seleccionar_sudoku(const tListaSudokus& l, const string& tipo) {
    if (dame_num_elems(l) == 0)
        return -1;

    cout << "\n--- Sudokus " << tipo << " disponibles ---\n";
    mostrar_lista(l);

    int pos = -1;
    cout << "Elige un sudoku (1-" << dame_num_elems(l) << "): ";
    cin >> pos;
    while (pos < 1 || pos > dame_num_elems(l)) {
        cout << "Posicion no valida. Elige entre 1 y "
             << dame_num_elems(l) << ": ";
        cin >> pos;
    }
    return pos - 1; 
}

int main() {
    const string FICHERO_NUEVOS     = "lista_sudokus.txt";
    const string FICHERO_COMENZADOS = "lista_partidas.txt";

    tListaSudokus lista_nuevos, lista_comenzados;
    inicializaLista(lista_nuevos);
    inicializaLista(lista_comenzados);

    if (!cargar_lista_sudokus_nuevos(FICHERO_NUEVOS, lista_nuevos)) {
        cerr << "Error: no se pudo abrir " << FICHERO_NUEVOS << endl;
        destruye_lista_Sudokus(lista_nuevos);
        destruye_lista_Sudokus(lista_comenzados);
        return 1;
    }

    cargar_lista_sudokus_comenzados(FICHERO_COMENZADOS, lista_comenzados);

    char opcion = ' ';
    bucle:
    do {
        cout << "\nPartida nueva (N), continuar partida (C) o "
             << "abandonar la aplicacion (A)? ";
        cin >> opcion;
        opcion = toupper(opcion);

        if (opcion == 'A')
            break;

        if (opcion != 'N' && opcion != 'C') {
            cout << "Opcion no valida.\n";
            goto bucle; // si la perosna no teclea la letra correcta vuelve a preguntar
        }

        if (opcion == 'C' && dame_num_elems(lista_comenzados) == 0) {
            cout << "No hay partidas comenzadas. Se inicia una partida nueva.\n";
            opcion = 'N';
        }

        if (opcion == 'N') {
            int pos = seleccionar_sudoku(lista_nuevos, "nuevos");
            if (pos == -1) {
                cout << "No quedan sudokus disponibles.\n";
                goto bucle; // si no quedan sudokus vuelve al principio del bucle
            }

            tSudoku s = dame_sudoku(lista_nuevos, pos);

            bool abandonado = jugar(s);

            if (abandonado && !terminado(s)) {
                insertar(lista_comenzados, s);
            }

        } else { 
            int pos = seleccionar_sudoku(lista_comenzados, "comenzados");
            if (pos == -1) goto bucle;

            tSudoku s = dame_sudoku(lista_comenzados, pos);
            eliminar(lista_comenzados, pos);

            bool abandonado = jugar(s);

            if (abandonado && !terminado(s)) {
                insertar(lista_comenzados, s);
            }
        }

    } while (opcion != 'A');

    guardar_lista_sudokus_comenzados(FICHERO_COMENZADOS, lista_comenzados);
    destruye_lista_Sudokus(lista_nuevos);
    destruye_lista_Sudokus(lista_comenzados);

    return 0;
}
