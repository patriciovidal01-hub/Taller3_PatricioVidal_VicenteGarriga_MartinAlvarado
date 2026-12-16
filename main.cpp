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
    ListaAdyacencia listaAdyacencia;
    ifstream f("articulos.txt");
    ifstream g("enlaces.txt");
    matriz.leerArticulos(f);
    f.clear();
    f.seekg(0);
    listaAdyacencia.leerArticulos(f);
    matriz.leerEnlaces(g);
    g.clear();
    g.seekg(0);
    listaAdyacencia.leerEnlaces(g);
    f.close();
    g.close();

    vector<string> caminoM = matriz.recorridoBFS("Tyrannosaurus", "Batman");
    vector<string> caminoLA = listaAdyacencia.recorridoBFS("Tyrannosaurus", "Batman");
    for (string c: caminoM) {
        cout << c << endl;
    }

    for (string d: caminoLA) {
        cout << d << endl;
    }
}
