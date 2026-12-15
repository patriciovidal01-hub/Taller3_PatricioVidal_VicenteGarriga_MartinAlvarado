//
// Created by patri on 14-12-2026.
//

#include "MatrizAdyacencia.h"
#include <vector>
using namespace std;
MatrizAdyacencia::MatrizAdyacencia(){};
MatrizAdyacencia::~MatrizAdyacencia(){};

const vector<vector<int> > &MatrizAdyacencia::getMatriz() const {
    return matrizAdyacencia;
}

void MatrizAdyacencia::inicializarGrafo(int size) {
    matrizAdyacencia.assign(size, vector<int>(size));
}

void MatrizAdyacencia::agregarArista(int indiceX, int indiceY) {
    matrizAdyacencia[indiceX][indiceY] = 1;
}



