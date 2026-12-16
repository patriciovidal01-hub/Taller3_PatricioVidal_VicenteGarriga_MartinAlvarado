# Taller 3: Red de artículos de Wikipedia (Grafos, BFS y DFS en C++)

**Estructuras de Datos — Segundo semestre, 2026**  
Universidad Católica del Norte, Escuela de Ingeniería, Sede Coquimbo

## Integrantes

- **Patricio Javier Vidal Veas** — 22.330.827-9 — ICCI — `patriciovidal01-hub`
- **Vicente Antonio Garriga Muñoz** — 22.380.392-k — ICCI — `vicentegarriga-stack`
- **Martín Ignacio Alvarado Lafferte** — 22.330.833-3 — ICCI — `Martinooski`

## Resumen del trabajo

Este proyecto implementa en C++ (utilizando únicamente la biblioteca estándar, sin librerías externas de grafos) la carga, representación y consulta de la red dirigida de artículos de Wikipedia del conjunto de datos **Wikispeedia (SNAP)**, compuesto por **4.604 artículos** y **119.882 enlaces dirigidos**.

El programa permite:

- Construir el grafo dirigido en tres representaciones distintas: **matriz de adyacencia**, **lista de adyacencia** y **lista de arcos**.
- Cargar **una sola representación a la vez** (o ninguna, como referencia) para medir por separado el consumo de memoria RAM de cada estructura mientras el programa espera una consulta.
- Encontrar caminos dirigidos entre dos artículos mediante implementaciones propias de **BFS** (búsqueda en anchura) y **DFS** (búsqueda en profundidad), reconstruyendo e imprimiendo únicamente los artículos que forman la ruta y su cantidad de clics (o indicando `sin camino`).
- Medir exclusivamente el tiempo de búsqueda (excluyendo la lectura de archivos y construcción del grafo) usando `<chrono>` (`std::chrono::steady_clock`), promediando **10 repeticiones** por cada algoritmo y par consultado.

## Estructura del repositorio

```text
.
├── main.cpp                # Menú interactivo, carga de archivos, consultas y medición con <chrono>
├── Grafo.h / Grafo.cpp     # Clase base abstracta: lectura de datos, BFS, DFS y reconstrucción de caminos
├── MatrizAdyacencia.h/.cpp # Representación mediante matriz de adyacencia (V x V)
├── ListaAdyacencia.h/.cpp  # Representación mediante lista de adyacencia (V listas de vecinos)
├── ListaArco.h/.cpp        # Representación mediante lista de arcos (vector de pares origen-destino)
├── CMakeLists.txt          # Configuración de compilación con CMake (-O2)
├── articulos.txt           # Lista ordenada de 4.604 artículos (uno por línea)
├── enlaces.txt             # 119.882 enlaces dirigidos en formato "origen destino"
└── README.md               # Documentación del proyecto
```

## Requisitos

- Compilador de C++ con soporte para C++17 o C++20 (por ejemplo, MinGW-w64 / GCC en Windows, GCC en Linux o Clang en macOS).
- Los archivos `articulos.txt` y `enlaces.txt` ubicados en el mismo directorio desde donde se ejecuta el binario.

## Compilación y ejecución (GitHub Codespaces)

1. Crear un **Codespace** desde la rama principal (`master`) del repositorio en GitHub.
2. En la terminal integrada del Codespace, compilar el programa con optimización **`-O2`**:

   ```bash
   g++ -std=c++20 -O2 -Wall main.cpp Grafo.cpp MatrizAdyacencia.cpp ListaAdyacencia.cpp ListaArco.cpp -o taller3
   ```

   *(También compila con `g++ -std=c++17 -O2 *.cpp -o taller3`).*

3. Ejecutar el programa:

   ```bash
   ./taller3
   ```

### Ejecución local en Windows (opcional)

Si se compila localmente con MinGW-w64 (o mediante CLion usando `CMakeLists.txt`, que ya incluye `-O2`):

```powershell
g++ -std=c++20 -O2 -Wall main.cpp Grafo.cpp MatrizAdyacencia.cpp ListaAdyacencia.cpp ListaArco.cpp -o taller3.exe
.\taller3.exe
```

## Modos de uso

Al iniciar el programa se despliega un menú para seleccionar qué representación construir:

1. **(1) Matriz de Adyacencia**
2. **(2) Lista de Arcos**
3. **(3) Lista de Adyacencia**
4. **(4) Ninguno (referencia de memoria / salir)**

- **Consulta interactiva de caminos y medición de tiempos:** tras seleccionar las opciones `1`, `2` o `3`, el programa lee `articulos.txt` y `enlaces.txt` una sola vez y solicita por consola el artículo de `Origen` y de `Destino` (con su nombre exacto, usando guiones bajos en lugar de espacios, por ejemplo `Easter_Island`). Ejecuta 10 repeticiones de BFS y 10 de DFS con `std::chrono::steady_clock` e imprime el camino reconstruido, la cantidad de clics (o `sin camino`) y el tiempo promedio en milisegundos. Al finalizar cada consulta permite realizar otra (`0`) o terminar (`1`).
- **Medición de memoria (una estructura a la vez):** al elegir `4`, el programa queda en espera sin construir ningún grafo ni abrir los archivos, permitiendo registrar la memoria base en el Administrador de tareas / Monitor de Actividad / `top`. Al elegir `1`, `2` o `3`, el grafo se carga por completo antes de solicitar `Origen:`, por lo que basta observar la memoria del proceso mientras espera la primera consulta.

## Diseño orientado a objetos (POO)

El diseño aplica herencia y polimorfismo con un propósito concreto (patrón *Template Method*): toda la lógica común —lectura de archivos, traducción de nombres a índices mediante búsqueda binaria (`std::lower_bound`), algoritmos BFS y DFS, y reconstrucción de caminos— se implementa **una única vez** en la clase base abstracta `Grafo`, delegando a cada clase hija solo el almacenamiento de los arcos y la obtención de vecinos. En `main.cpp` se utiliza un puntero polimórfico `Grafo*` para instanciar únicamente la estructura elegida por el usuario.

- **`Grafo` (`Grafo.h/.cpp`):** clase base abstracta que almacena `std::vector<std::string> vertices` en `protected`, implementa la lectura de archivos y los recorridos BFS/DFS, y declara tres métodos virtuales puros (`inicializarGrafo`, `agregarArista` y `obtenerVecinos`) además de un destructor virtual (`virtual ~Grafo() = default`).
- **`MatrizAdyacencia` (`MatrizAdyacencia.h/.cpp`):** hereda de `Grafo` y almacena `std::vector<std::vector<int>> matrizAdyacencia` de tamaño $V \times V$ inicializada en `0`, guardando `1` en `[indiceX][indiceY]` para cada enlace dirigido.
- **`ListaAdyacencia` (`ListaAdyacencia.h/.cpp`):** hereda de `Grafo` y almacena `std::vector<std::vector<int>> aristas` con $V$ vectores internos, donde `aristas[u]` contiene únicamente los índices de los artículos a los que apunta `u`.
- **`ListaArco` (`ListaArco.h/.cpp`):** hereda de `Grafo` y almacena `std::vector<edge> aristas` (con `using edge = std::pair<int, int>;`), guardando todos los arcos dirigidos `(origen, destino)` en un vector plano que se recorre secuencialmente para buscar los vecinos salientes de un vértice.

## Documentación de funciones

### Carga de datos

| Archivo | Función / método | Descripción breve |
| :--- | :--- | :--- |
| `Grafo.cpp` | `Grafo::leerArticulos(std::ifstream &archivo)` | Lee `articulos.txt` línea por línea y almacena los nombres ordenados en el vector `vertices`. |
| `Grafo.cpp` | `Grafo::leerEnlaces(std::ifstream &archivo)` | Invoca `inicializarGrafo(size)`, lee los pares `origen destino` de `enlaces.txt`, obtiene sus índices con `std::lower_bound` e inserta cada arco válido mediante `agregarArista`. |

### Representación del grafo

| Archivo | Función / método | Descripción breve |
| :--- | :--- | :--- |
| `Grafo.cpp` | `Grafo::getVertices()` | Devuelve una referencia constante (`const &`) al vector de nombres de artículos `vertices`. |
| `MatrizAdyacencia.cpp` | `MatrizAdyacencia::inicializarGrafo(int size)` | Reserva e inicializa en `0` la matriz `matrizAdyacencia` de dimensión `size x size`. |
| `MatrizAdyacencia.cpp` | `MatrizAdyacencia::agregarArista(int indiceX, int indiceY)` | Marca `matrizAdyacencia[indiceX][indiceY] = 1` para registrar el enlace dirigido. |
| `MatrizAdyacencia.cpp` | `MatrizAdyacencia::obtenerVecinos(int indice, std::vector<int> &vecinos)` | Recorre la fila `indice` completa y agrega a `vecinos` cada columna `i` con valor `1`. |
| `MatrizAdyacencia.cpp` | `MatrizAdyacencia::getMatriz()` | Devuelve una referencia constante (`const &`) a la matriz de adyacencia interna. |
| `ListaAdyacencia.cpp` | `ListaAdyacencia::inicializarGrafo(int size)` | Redimensiona `aristas` a `size` listas vacías (una por artículo). |
| `ListaAdyacencia.cpp` | `ListaAdyacencia::agregarArista(int indiceX, int indiceY)` | Inserta `indiceY` al final de la lista de vecinos `aristas[indiceX]`. |
| `ListaAdyacencia.cpp` | `ListaAdyacencia::obtenerVecinos(int indice, std::vector<int> &vecinos)` | Asigna directamente `aristas[indice]` en `vecinos` sin explorar vértices no adyacentes. |
| `ListaArco.cpp` | `ListaArco::inicializarGrafo(int size)` | Implementación vacía requerida por la interfaz de `Grafo` (el vector de arcos crece dinámicamente). |
| `ListaArco.cpp` | `ListaArco::agregarArista(int indiceX, int indiceY)` | Agrega el par `{indiceX, indiceY}` al final del vector `aristas`. |
| `ListaArco.cpp` | `ListaArco::obtenerVecinos(int indice, std::vector<int> &vecinos)` | Recorre todos los arcos de `aristas` y agrega `.second` a `vecinos` cuando `.first == indice`. |

### Búsquedas (BFS y DFS) y reconstrucción

| Archivo | Función / método | Descripción breve |
| :--- | :--- | :--- |
| `Grafo.cpp` | `Grafo::recorridoBFS(std::string inicio, std::string destino)` | Implementación propia de BFS con `std::queue<int>`, vector `visited`, registro de predecesores `padre` y reconstrucción del camino mínimo (`std::reverse`). Devuelve el camino de nombres o un vector vacío si no existe ruta. |
| `Grafo.cpp` | `Grafo::recorridoDFS(std::string inicio, std::string destino)` | Implementación propia de DFS iterativo con `std::stack<int>`, vector `visited`, registro de predecesores `padre` y reconstrucción del camino encontrado (`std::reverse`). Devuelve el camino de nombres o un vector vacío si no existe ruta. |

### Interfaz por consola y medición de tiempo

| Archivo | Función / método | Descripción breve |
| :--- | :--- | :--- |
| `main.cpp` | `imprimirCamino(const string& algoritmo, const vector<string>& camino)` | Imprime el resultado formateado (`algoritmo (N clics): A -> B -> ...`) o `algoritmo: sin camino` si el vector está vacío. |
| `main.cpp` | `main()` | Muestra el menú de selección de representación, instancia dinámicamente la subclase elegida (`Grafo*`), carga los archivos, recibe consultas `Origen`/`Destino`, mide el promedio de 10 ejecuciones de BFS y DFS con `std::chrono::steady_clock` y libera la memoria (`delete grafo`). |

## Fuente de datos

Stanford Network Analysis Project (SNAP) — *Wikispeedia navigation paths*:  
https://snap.stanford.edu/data/wikispeedia.html

- Robert West, Joelle Pineau y Doina Precup (2009). *Wikispeedia: An Online Game for Inferring Semantic Distances between Concepts*. 21st International Joint Conference on Artificial Intelligence (IJCAI).
