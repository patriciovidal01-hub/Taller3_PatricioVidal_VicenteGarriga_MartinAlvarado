#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
#include <string>
#include "Grafo.h"
#include "MatrizAdyacencia.h"
#include "ListaArco.h"
#include "ListaAdyacencia.h"

using namespace std;

int main() {
    MatrizAdyacencia matriz;
    ifstream f("articulos.txt");
    ifstream g("enlaces.txt");
    matriz.leerArticulos(f);
    matriz.leerEnlaces(g);
    f.close();

    vector<string> camino = matriz.recorridoBFS("Tyrannosaurus", "Batman");
    for (string c: camino) {
        cout << c << endl;
    }
}
