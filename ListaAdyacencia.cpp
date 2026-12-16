//
// Created by patri on 15-12-2026.
//

#include "ListaAdyacencia.h"
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;


ListaAdyacencia::ListaAdyacencia() {}
ListaAdyacencia::~ListaAdyacencia() {}

void ListaAdyacencia::inicializarGrafo(int size) {
    aristas.resize(size);
}

void ListaAdyacencia::agregarArista(int indiceX, int indiceY) {
    aristas[indiceX].push_back(indiceY);
}

void ListaAdyacencia::obtenerVecinos(int indice, std::vector<int> &vecinos) {
    vecinos = aristas[indice];
}


