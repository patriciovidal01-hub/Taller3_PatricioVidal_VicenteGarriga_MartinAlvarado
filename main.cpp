#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
#include <string>
#include "Grafo.h"
#include "MatrizAdyacencia.h"
#include "ListaArco.h"
#include "ListaAdyacencia.h"
#include <chrono>

using namespace std;

int main() {
    ifstream f("articulos.txt");
    ifstream g("enlaces.txt");

    cout << "Bienvenido a una demostración del recorrido BFS Y DFS" << endl;
    cout << "¿Con cuál quieres probar?" << endl;
    cout << "Matriz de Adyacencia (1)" << endl;
    cout << "Lista de Arco (2)" << endl;
    cout << "Lista de Adyacencia (3)" << endl;
    cout << "Ninguno (4)" << endl;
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
            cout << "Entiendo, adiós!" << endl;
            cin >> opcion;
            return 0;
        default:
            cout << "Opción equivocada" << endl;
            return 0;
    }
    if (f.is_open() && g.is_open()) {
        grafo->leerArticulos(f);
        f.close();
        grafo->leerEnlaces(g);
        g.close();
    } else {cout << "No se pudo cargar el archivo, lo sentimos" << endl; delete grafo; return 0;}

    vector<string> caminoBFS;
    vector<string> caminoDFS;
    double ms = 0.0;
    int opcion2 = 0;

    string inicio;
    string destino;

    while (opcion2 == 0) {

        cout << "Elige el inicio de tu ruta: " << endl;
        cin >> inicio;

        cout << "Elige el destino de tu ruta: " << endl;
        cin >> destino;

        for (int i = 0; i < 10; i++) {
            auto tInicio = std::chrono::steady_clock::now();
            caminoBFS = grafo->recorridoBFS(inicio, destino);
            auto tFin = std::chrono::steady_clock::now();

            cout << caminoBFS.size() << endl;
            /*
            if (!caminoBFS.empty()) {

                cout << "------ BFS ------" << endl;
                for (string s: caminoBFS) {
                    cout << s << " --- ";
                }
                cout << endl;

                int clicks = caminoBFS.size()-1;
                cout << "BFS: " << clicks << " clicks" << endl;
            } else {
                cout << "BFS: sin camino" << endl;
            }
            caminoDFS = grafo->recorridoDFS(inicio, destino);
            if (!caminoDFS.empty()) {
                 cout << "------ DFS ------" << endl;
                 for (string s: caminoDFS) {
                     cout << s << " --- ";
                 }
                 cout << endl;

                int clicks = caminoDFS.size()-1;
                cout << "DFS: " << clicks << " clicks" << endl;
            } else {
                cout << "DFS: sin camino" << endl;
            }
            cout << "Aviso" << endl;
            */
            ms += std::chrono::duration<double, std::milli>(tFin - tInicio).count();
        }
        cout << "El tiempo BFS en ms es: " << (ms/10.0) << endl;
        ms = 0.0;

        for (int i = 0; i < 10; i++) {
            auto tInicio = std::chrono::steady_clock::now();
            caminoDFS = grafo->recorridoDFS(inicio, destino);
            auto tFin = std::chrono::steady_clock::now();

            cout << caminoDFS.size() << endl;
            /*
            if (!caminoBFS.empty()) {

                cout << "------ BFS ------" << endl;
                for (string s: caminoBFS) {
                    cout << s << " --- ";
                }
                cout << endl;

                int clicks = caminoBFS.size()-1;
                cout << "BFS: " << clicks << " clicks" << endl;
            } else {
                cout << "BFS: sin camino" << endl;
            }
            caminoDFS = grafo->recorridoDFS(inicio, destino);
            if (!caminoDFS.empty()) {
                 cout << "------ DFS ------" << endl;
                 for (string s: caminoDFS) {
                     cout << s << " --- ";
                 }
                 cout << endl;

                int clicks = caminoDFS.size()-1;
                cout << "DFS: " << clicks << " clicks" << endl;
            } else {
                cout << "DFS: sin camino" << endl;
            }
            cout << "Aviso" << endl;
            */
            ms += std::chrono::duration<double, std::milli>(tFin - tInicio).count();
        }
        cout << "El tiempo DFS en ms es: " << (ms/10.0) << endl;
        ms = 0.0;

        cout << "Aviso" << endl;
        cin >> opcion2;
    }
    delete grafo;
}
