//
// Created by patri on 15-12-2026.
//

#ifndef TALLER3_PATRICIOVIDAL_VICENTEGARRIGA_MARTINALVARADO_LISTAADYACENCIA_H
#define TALLER3_PATRICIOVIDAL_VICENTEGARRIGA_MARTINALVARADO_LISTAADYACENCIA_H
#include "Grafo.h"
#include <vector>
#include <utility>

class ListaAdyacencia : public Grafo {
    public:
        ListaAdyacencia();
        ~ListaAdyacencia();
        void inicializarGrafo(int size) override;
        void agregarArista(int indiceX, int indiceY) override;
        std::vector<std::string> recorridoBFS(std::string inicio, std::string destino) override;
    private:
        std::vector<std::vector<int>> aristas;
};


#endif //TALLER3_PATRICIOVIDAL_VICENTEGARRIGA_MARTINALVARADO_LISTAADYACENCIA_H
