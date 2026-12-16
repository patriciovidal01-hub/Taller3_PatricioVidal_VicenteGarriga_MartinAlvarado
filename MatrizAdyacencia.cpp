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

vector<string> MatrizAdyacencia::recorridoBFS(string inicio, string destino) {
    vector<int> padre;
    vector<string> camino;
    padre.assign(vertices.size(), -1);
    vector<bool> visited(vertices.size(), false);
    queue<pair<int, int>> check;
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
    int distancia = 0;
    check.push(pair(indiceIn, 0));
    visited[indiceIn] = true;
    while(!check.empty()) {
        pair<int, int> p = check.front();
        int indice = p.first;
        int distancia = p.second;
        check.pop();
        if (indiceDs == indice) {
            int actual = indiceDs;
            while (actual != -1) {
                camino.push_back(vertices[actual]);
                actual = padre[actual];

            }
            std::reverse(camino.begin(), camino.end());
            return camino;
        }
        const vector<int>& aristas = matrizAdyacencia[indice];

        for (int i = 0; i < aristas.size(); i++) {
            if (!visited[i] && aristas[i] == 1) {
                check.push(pair(i, distancia+1));
                visited[i] = true;
                padre[i] = indice;
            }
        }
    }

    return {};
}

