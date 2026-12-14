#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
using namespace std;

class MatrizAdyacencia {
public:
    MatrizAdyacencia(){};
    ~MatrizAdyacencia(){};

    /* Hay que leer los archivos, articulos.txt y enlaces.txt
    articulos son los vértices y enlaces las aristas.
    */
    //Digamos que esta va a ser la lectura para una matriz de adyacencia.
    void readFileMatriz(string text1, string text2) {
        ifstream f(text1);
        ifstream t(text2);
        if (!f.is_open()) {
            cerr << "¡Error!, ¡Error!, no se ha encontrado el archivo" << endl;
            return;
        }

        string line;
        while (getline(f, line)) {
            //Leer cada articulo - Importante para después la creación de grafos.
            if (line != "") { sites.push_back(line); } // Agrega el artículo.
        }
        int size = sites.size();
        matrizAdyacencia.assign(size, vector<int>(size));

        if (!t.is_open()) {
            cerr << "¡Error!, ¡Error!, no se ha encontrado el archivo" << endl;
            return;
        }

        string site, conexion;
        while (t >> site >> conexion) {
            int indiceX = -1, indiceY = -1;

            vector<string>::iterator resultado = lower_bound(sites.begin(), sites.end(), site);
            // Buscar la posición del primer articulo en la matriz
            if (resultado != sites.end() && *resultado == site) {
                indiceX = resultado - sites.begin();
            }
            resultado = lower_bound(sites.begin(), sites.end(), conexion);
            // Buscar la posición del segundo articulo en la matriz
            if (resultado != sites.end() && *resultado == conexion) {
                indiceY = resultado - sites.begin();
            }

            if (indiceX >= 0 && indiceX < size && indiceY >= 0 && indiceY < size) {
                matrizAdyacencia[indiceX][indiceY] = 1;
            }
        }
        f.close();
        return;
    }

private:
    vector<vector<int> > matrizAdyacencia;
    vector<string> sites;
};

int main() {
    MatrizAdyacencia matriz;
    matriz.readFileMatriz("articulos.txt", "enlaces.txt");
    return 0;
}
