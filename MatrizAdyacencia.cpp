//
// Created by patri on 14-12-2026.
//

#include "MatrizAdyacencia.h"
#include <vector>
#include <queue>
#include <iostream>
#include <algorithm>
#include <fstream>
#include <stack>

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

void MatrizAdyacencia::obtenerVecinos(int indice, std::vector<int> &vecinos) {

    const vector<int>& aristas = matrizAdyacencia[indice];

    for (int i = 0; i < aristas.size(); i++) {
        if (aristas[i] == 1) {
            vecinos.push_back(i);
        }
    }
}

