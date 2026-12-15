#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
#include <string>
#include "MatrizAdyacencia.h"
using namespace std;

using edge = pair<int, int>;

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
    vector<edge> aristas;
};


int main() {
    MatrizAdyacencia matriz;
    matriz.readFileMatriz("articulos.txt", "enlaces.txt");
    cout << matriz.getSites().size() << endl;
    int contador = 0;
    for (int i = 0; i < matriz.getSites().size(); i++) {
        for (int j = 0; j < matriz.getSites().size(); j++) {
            if (matriz.getMatriz()[i][j] == 1) {
                contador++;
            }
        }
    }
    cout << contador << endl;
    return 0;
}
