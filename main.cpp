#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include "Grafo.h"
#include "MatrizAdyacencia.h"
#include "ListaArco.h"
#include "ListaAdyacencia.h"

using namespace std;

void imprimirCamino(const string& algoritmo, const vector<string>& camino) {
    if (camino.empty()) {
        cout << algoritmo << ": sin camino" << endl;
        return;
    }
    int clics = static_cast<int>(camino.size()) - 1;
    cout << algoritmo << " (" << clics << " clics): ";
    for (size_t i = 0; i < camino.size(); i++) {
        if (i > 0) cout << " -> ";
        cout << camino[i];
    }
    cout << endl;
}

int main() {
    cout << "Bienvenido a una demostracion del recorrido BFS y DFS" << endl;
    cout << "Con cual representacion quieres probar?" << endl;
    cout << "  (1) Matriz de Adyacencia" << endl;
    cout << "  (2) Lista de Arcos" << endl;
    cout << "  (3) Lista de Adyacencia" << endl;
    cout << "  (4) Ninguno (referencia de memoria / salir)" << endl;

    int opcion;
    cin >> opcion;

    Grafo* grafo = nullptr;
    switch (opcion) {
        case 1:
            grafo = new MatrizAdyacencia();
            break;
        case 2:
            grafo = new ListaArco();
            break;
        case 3:
            grafo = new ListaAdyacencia();
            break;
        case 4:
            cout << "Sin grafo construido. Ingresa un numero para salir: ";
            cin >> opcion;
            return 0;
        default:
            cout << "Opcion equivocada" << endl;
            return 0;
    }

    ifstream f("articulos.txt");
    ifstream g("enlaces.txt");
    if (f.is_open() && g.is_open()) {
        grafo->leerArticulos(f);
        f.close();
        grafo->leerEnlaces(g);
        g.close();
    } else {
        cerr << "Error: no se pudieron abrir articulos.txt o enlaces.txt" << endl;
        delete grafo;
        return 1;
    }

    vector<string> caminoBFS;
    vector<string> caminoDFS;
    int continuar = 0;

    while (continuar == 0) {
        string inicio, destino;
        cout << "\nOrigen: ";
        cin >> inicio;
        cout << "Destino: ";
        cin >> destino;

        double tiempoBFS = 0.0;
        for (int i = 0; i < 10; i++) {
            auto tInicio = chrono::steady_clock::now();
            caminoBFS = grafo->recorridoBFS(inicio, destino);
            auto tFin = chrono::steady_clock::now();
            tiempoBFS += chrono::duration<double, milli>(tFin - tInicio).count();
        }

        double tiempoDFS = 0.0;
        for (int i = 0; i < 10; i++) {
            auto tInicio = chrono::steady_clock::now();
            caminoDFS = grafo->recorridoDFS(inicio, destino);
            auto tFin = chrono::steady_clock::now();
            tiempoDFS += chrono::duration<double, milli>(tFin - tInicio).count();
        }

        cout << endl;
        imprimirCamino("BFS", caminoBFS);
        cout << "Tiempo promedio BFS (10 repeticiones): " << (tiempoBFS / 10.0) << " ms" << endl;

        cout << endl;
        imprimirCamino("DFS", caminoDFS);
        cout << "Tiempo promedio DFS (10 repeticiones): " << (tiempoDFS / 10.0) << " ms" << endl;

        cout << "\nDeseas realizar otra consulta? (0 = Si, 1 = No): ";
        cin >> continuar;
    }

    delete grafo;
    return 0;
}