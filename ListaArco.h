//
// Created by patri on 15-12-2026.
//

#ifndef TALLER3_PATRICIOVIDAL_VICENTEGARRIGA_MARTINALVARADO_LISTAARCO_H
#define TALLER3_PATRICIOVIDAL_VICENTEGARRIGA_MARTINALVARADO_LISTAARCO_H
#include <format>

#include "Grafo.h"
#include <utility>
#include <vector>
using edge = std::pair<int, int>;

class ListaArco : public Grafo{
    public:
        ListaArco();
        ~ListaArco();
        void agregarArista(int indiceX, int indiceY) override;
        void inicializarGrafo(int size) override;
        void obtenerVecinos(int indice, std::vector<int> &vecinos) override;
    private:
        std::vector<edge> aristas;

};


#endif //TALLER3_PATRICIOVIDAL_VICENTEGARRIGA_MARTINALVARADO_LISTAARCO_H
