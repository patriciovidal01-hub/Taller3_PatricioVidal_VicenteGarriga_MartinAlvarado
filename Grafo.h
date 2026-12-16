//
// Created by patri on 14-12-2026.
//

#ifndef TALLER3_PATRICIOVIDAL_VICENTEGARRIGA_MARTINALVARADO_GRAFO_H
#define TALLER3_PATRICIOVIDAL_VICENTEGARRIGA_MARTINALVARADO_GRAFO_H
#include <vector>
#include <string>
#include <fstream>

class Grafo {
    public:
        Grafo();
        virtual ~Grafo() = default;
        void leerArticulos(std::ifstream &archivo);
        void leerEnlaces(std::ifstream &archivo);
        virtual void inicializarGrafo(int size) = 0;
        virtual void agregarArista(int indiceX, int indiceY) = 0;
        std::vector<std::string> recorridoBFS(std::string inicio, std::string destino);
        std::vector<std::string> recorridoDFS(std::string inicio, std::string destino);
        virtual void obtenerVecinos(int indice, std::vector<int>& vecinos) = 0;
        const std::vector<std::string>& getVertices() const;
    protected:
        std::vector<std::string> vertices;
};


#endif //TALLER3_PATRICIOVIDAL_VICENTEGARRIGA_MARTINALVARADO_GRAFO_H
