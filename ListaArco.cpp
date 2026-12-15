//
// Created by patri on 15-12-2026.
//

#include "ListaArco.h"
#include <utility>
#include <vector>
using edge = std::pair<int, int>;

ListaArco::ListaArco() {}
ListaArco::~ListaArco() {}

void ListaArco::inicializarGrafo(int size) {}

void ListaArco::agregarArista(int indiceX, int indiceY) {
    edge vertice = std::pair<int, int>(indiceX, indiceY);
    aristas.push_back(vertice);
}


