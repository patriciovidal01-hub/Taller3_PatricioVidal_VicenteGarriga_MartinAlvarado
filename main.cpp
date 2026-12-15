#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
#include <string>
#include "Grafo.h"
#include "MatrizAdyacencia.h"
using namespace std;
class ListaArco {
public:
    ListaArco();

    ~ListaArco();

    void readFileListaArcos(string text1, string text2) {
        ifstream f(text1);
        ifstream t(text2);
        if (!f.is_open()) {
            cerr << "¡Error!, ¡Error!, no se ha encontrado el archivo" << endl;
            return;
        }

        string line;
        while (getline(f, line)) {
            //Leer cada articulo - Importante para después la creación de grafos.
            if (line != ""){vertices.push_back(line)};

        }

        if (!t.is_open()) {
            cerr << "¡Error!, ¡Error!, no se ha encontrado el archivo" << endl;
            return;
        }

        string site, conexion;
        while (t >> site >> conexion) {
            edge vertice = pair<int, int>(site, conexion);
            aristas.push_back(vertice);
        }
        f.close();
        return;
    }

private:
    vector<string> vertices;
};


int main() {
    MatrizAdyacencia matriz;
    return 0;
}
