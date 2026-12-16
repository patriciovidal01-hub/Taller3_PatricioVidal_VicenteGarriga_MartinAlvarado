//
// Created by patri on 14-12-2026.
//

#include "Grafo.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
#include <string>
#include <queue>
#include <stack>
using namespace std;

Grafo::Grafo() = default;

void Grafo::leerArticulos(std::ifstream &archivo) {
    std::string line;
    while (getline(archivo, line)) {
        //Leer cada articulo - Importante para después la creación de grafos.
        if (!line.empty()){vertices.push_back(line);}
    }
}

void Grafo::leerEnlaces(std::ifstream &archivo) {
    int size = vertices.size();
    inicializarGrafo(size);
    std::string site, conexion;
    while (archivo >> site >> conexion) {
        int indiceX = -1, indiceY = -1;

        auto resultado = lower_bound(vertices.begin(), vertices.end(), site);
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
            agregarArista(indiceX, indiceY);
        }

    }
}

std::vector<std::string> Grafo::recorridoBFS(std::string inicio, std::string destino) {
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
    vector<int> vecinos;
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
        vecinos.clear();
        obtenerVecinos(indice, vecinos);

        for (int i = 0; i < vecinos.size(); i++) {
                int posicion = vecinos[i];
                if (!visited[posicion]) {
                    check.push(posicion);
                    visited[posicion] = true;
                    padre[posicion] = indice;
                }
            }
        }
    return{};
}

std::vector<std::string> Grafo::recorridoDFS(std::string inicio, std::string destino) {
    vector<int> padre;
    vector<string> camino;
    padre.assign(vertices.size(), -1);
    vector<bool> visited(vertices.size(), false);
    stack<int> check;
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
    vector<int> vecinos;
    check.push(indiceIn);
    visited[indiceIn] = true;
    while(!check.empty()) {
        int p = check.top();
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
        vecinos.clear();
        obtenerVecinos(indice, vecinos);

        for (int i = 0; i < vecinos.size(); i++) {
            int posicion = vecinos[i];
            if (!visited[posicion]) {
                check.push(posicion);
                visited[posicion] = true;
                padre[posicion] = indice;
            }
        }
    }
    return{};
}




const std::vector<std::string> &Grafo::getVertices() const {
    return vertices;
}
