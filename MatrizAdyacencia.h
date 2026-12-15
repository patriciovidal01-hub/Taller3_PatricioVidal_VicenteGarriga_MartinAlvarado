//
// Created by patri on 14-12-2026.
//
#include <vector>
#include <string>
#ifndef TALLER3_PATRICIOVIDAL_VICENTEGARRIGA_MARTINALVARADO_MATRIZADYACENCIA_H
#define TALLER3_PATRICIOVIDAL_VICENTEGARRIGA_MARTINALVARADO_MATRIZADYACENCIA_H

class MatrizAdyacencia {
    public:
    MatrizAdyacencia();
    ~MatrizAdyacencia();
    void readFileMatriz(std::string text1, std::string text2);
    const std::vector<std::vector<int>>& getMatriz() const;
    const std::vector<std::string>& getSites() const;

private:
    std::vector<std::vector<int>> matrizAdyacencia;
    std::vector<std::string> vertices;
};


#endif //TALLER3_PATRICIOVIDAL_VICENTEGARRIGA_MARTINALVARADO_MATRIZADYACENCIA_H
