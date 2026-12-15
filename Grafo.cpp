//
// Created by patri on 14-12-2026.
//

#include "Grafo.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
#include <string>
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

const std::vector<std::string> &Grafo::getVertices() const {
    return vertices;
}
