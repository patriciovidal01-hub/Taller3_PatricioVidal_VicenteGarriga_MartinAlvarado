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
    virtual void AgregarArista(int indiceX, int indiceY) = 0;
    protected:
    std::vector<std::string> vertices;
};


#endif //TALLER3_PATRICIOVIDAL_VICENTEGARRIGA_MARTINALVARADO_GRAFO_H
