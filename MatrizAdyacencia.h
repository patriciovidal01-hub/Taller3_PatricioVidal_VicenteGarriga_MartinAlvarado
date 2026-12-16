//
// Created by patri on 14-12-2026.
//
#ifndef TALLER3_PATRICIOVIDAL_VICENTEGARRIGA_MARTINALVARADO_MATRIZADYACENCIA_H
#define TALLER3_PATRICIOVIDAL_VICENTEGARRIGA_MARTINALVARADO_MATRIZADYACENCIA_H
#include <vector>
#include <string>
#include "Grafo.h"

class MatrizAdyacencia : public Grafo{
    public:
        MatrizAdyacencia();
        ~MatrizAdyacencia();
        const std::vector<std::vector<int>>& getMatriz() const;
        void inicializarGrafo(int size) override;
        void agregarArista(int indiceX, int indiceY) override;
        std::vector<std::string> recorridoBFS(std::string inicio, std::string destino) override;
    private:
        std::vector<std::vector<int>> matrizAdyacencia;
};


#endif //TALLER3_PATRICIOVIDAL_VICENTEGARRIGA_MARTINALVARADO_MATRIZADYACENCIA_H
