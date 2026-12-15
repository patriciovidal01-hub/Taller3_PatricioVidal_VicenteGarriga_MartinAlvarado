//
// Created by patri on 14-12-2026.
//

#include "MatrizAdyacencia.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
#include <string>
using namespace std;
MatrizAdyacencia::MatrizAdyacencia(){};
MatrizAdyacencia::~MatrizAdyacencia(){};

void MatrizAdyacencia::readFileMatriz(string text1, string text2) {
    ifstream f(text1);
    ifstream t(text2);
    if (!f.is_open()) {
        cerr << "¡Error!, ¡Error!, no se ha encontrado el archivo" << endl;
        return;
    }

    string line;
    while (getline(f, line)) {
        //Leer cada articulo - Importante para después la creación de grafos.
        if (line != "") { vertices.push_back(line); } // Agrega el artículo.
    }
    int size = vertices.size();
    matrizAdyacencia.assign(size, vector<int>(size));

    if (!t.is_open()) {
        cerr << "¡Error!, ¡Error!, no se ha encontrado el archivo" << endl;
        return;
    }

    string site, conexion;
    while (t >> site >> conexion) {
        int indiceX = -1, indiceY = -1;

        vector<string>::iterator resultado = lower_bound(vertices.begin(), vertices.end(), site);
        // Buscar la posición del primer articulo en la matriz
        if (resultado != vertices.end() && *resultado == site) {
            indiceX = resultado - vertices.begin();
        }
        resultado = lower_bound(vertices.begin(), vertices.end(), conexion);
        // Buscar la posición del segundo articulo en la matriz
        if (resultado != vertices.end() && *resultado == conexion) {
            indiceY = resultado - vertices.begin();
        }

        if (indiceX >= 0 && indiceX < size && indiceY >= 0 && indiceY < size) {
            matrizAdyacencia[indiceX][indiceY] = 1;
        }
    }
    f.close();
    return;
}


const vector<vector<int> > &MatrizAdyacencia::getMatriz() const {
    return matrizAdyacencia;
}

const vector<string> &MatrizAdyacencia::getSites() const {
    return vertices;
}
