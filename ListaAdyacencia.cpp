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

std::vector<std::string> ListaAdyacencia::recorridoBFS(std::string inicio, std::string destino) {
    vector<int> padre;
    vector<string> camino;
    padre.assign(vertices.size(), -1);
    vector<bool> visited(vertices.size(), false);
    queue<int> check;
    int indiceIn = -1;
    int indiceDs = -1;
    auto resultado = lower_bound(vertices.begin(), vertices.end(), inicio);
    // Buscar la posición del primer articulo en la matriz
    if (resultado != vertices.end() && *resultado == inicio) {
        indiceIn = resultado - vertices.begin();
    }
    resultado = lower_bound(vertices.begin(), vertices.end(), destino);
    // Buscar la posición del segundo articulo en la matriz
    if (resultado != vertices.end() && *resultado == destino) {
        indiceDs = resultado - vertices.begin();
    }

    if (indiceIn == -1 || indiceDs == -1) {
        return {};
    }
    check.push(indiceIn);
    visited[indiceIn] = true;
    while(!check.empty()) {
        int p = check.front();
        int indice = p;
        check.pop();
        if (indiceDs == indice) {
            int actual = indiceDs;
            while (actual != -1) {
                camino.push_back(vertices[actual]);
                actual = padre[actual];

            }
            reverse(camino.begin(), camino.end());
            return camino;
        }

        const vector<int>& aristasR = aristas[indice];

        for (int i = 0; i < aristasR.size(); i++) {
            int posicion = aristasR[i];
            if (!visited[posicion]) {
                check.push(posicion);
                visited[posicion] = true;
                padre[posicion] = indice;
            }
        }
    }

    return {};


}
