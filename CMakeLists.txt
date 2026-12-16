cmake_minimum_required(VERSION 4.3)
project(Taller3_PatricioVidal_VicenteGarriga_MartinAlvarado)

set(CMAKE_CXX_STANDARD 20)
add_compile_options(-O2)

add_executable(Taller3_PatricioVidal_VicenteGarriga_MartinAlvarado
        main.cpp
        MatrizAdyacencia.cpp
        MatrizAdyacencia.h
        Grafo.cpp
        Grafo.h
        ListaArco.cpp
        ListaArco.h
        ListaAdyacencia.cpp
        ListaAdyacencia.h
)
