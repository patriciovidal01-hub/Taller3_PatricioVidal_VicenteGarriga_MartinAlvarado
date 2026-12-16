//
// Created by patri on 15-12-2026.
//

#include "ListaArco.h"
#include <utility>
#include <vector>
#include <queue>
using edge = std::pair<int, int>;
using namespace std;

ListaArco::ListaArco() {}
ListaArco::~ListaArco() {}

void ListaArco::inicializarGrafo(int size) {}

void ListaArco::agregarArista(int indiceX, int indiceY) {
    edge vertice = std::pair<int, int>(indiceX, indiceY);
    aristas.push_back(vertice);
}

void ListaArco::obtenerVecinos(int indice, std::vector<int> &vecinos) {
    const vector<edge>& aristasR = aristas;
    for (int i = 0; i < aristasR.size(); i++) {
        if (aristasR[i].first == indice) {
            vecinos.push_back(aristasR[i].second);
        }
    }
}
