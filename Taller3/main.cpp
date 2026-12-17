// Taller 3 - Red de artículos de Wikipedia (Estructura de Datos)
//
// Uso:
//   wiki                consultas, con las tres representaciones
//   wiki matriz         consultas, construyendo solo la matriz
//   wiki lista          consultas, construyendo solo la lista de adyacencia
//   wiki arcos          consultas, construyendo solo la lista de arcos
//   wiki ninguno        sin grafo (referencia para medir memoria)
//   wiki experimentos   genera las tablas de largos y tiempos

#include <chrono>
#include <cstdio>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "Buscador.h"
#include "Grafo.h"
#include "Wikipedia.h"

namespace {

const int REPETICIONES = 10;

struct Representacion {
    std::string nombre;
    std::unique_ptr<Grafo> grafo;
};

using Algoritmo = std::vector<int> (Buscador::*)(int, int) const;

void mostrarCamino(const std::string& titulo, const std::vector<int>& camino,
                   const Wikipedia& wiki) {
    if (camino.empty()) {
        std::cout << titulo << ": no existe un camino\n";
        return;
    }
    std::cout << titulo << " (" << camino.size() - 1 << " clics): ";
    for (std::size_t i = 0; i < camino.size(); ++i) {
        if (i > 0) std::cout << " -> ";
        std::cout << wiki.nombre(camino[i]);
    }
    std::cout << '\n';
}

// Pide un artículo hasta que exista. Devuelve -1 para terminar.
int pedirArticulo(const std::string& etiqueta, const Wikipedia& wiki) {
    std::string texto;
    while (true) {
        std::cout << etiqueta << std::flush;
        if (!(std::cin >> texto) || texto == "salir") return -1;
        const int id = wiki.buscar(texto);
        if (id != -1) return id;
        std::cout << "  El artículo \"" << texto
                  << "\" no existe (use _ en vez de espacios).\n";
    }
}

void consultar(const Grafo& grafo, const Wikipedia& wiki) {
    const Buscador buscador(grafo);
    std::cout << "Escriba \"salir\" para terminar.\n";
    while (true) {
        std::cout << '\n';
        const int origen = pedirArticulo("Origen:  ", wiki);
        if (origen == -1) break;
        const int destino = pedirArticulo("Destino: ", wiki);
        if (destino == -1) break;
        std::cout << '\n';
        mostrarCamino("BFS", buscador.bfs(origen, destino), wiki);
        mostrarCamino("DFS", buscador.dfs(origen, destino), wiki);
    }
}

// Promedio en ms de REPETICIONES búsquedas. Solo se cronometra la búsqueda.
double medir(const Buscador& buscador, Algoritmo algoritmo, int origen,
             int destino, std::vector<int>& camino) {
    double total = 0.0;
    for (int i = 0; i < REPETICIONES; ++i) {
        const auto inicio = std::chrono::steady_clock::now();
        camino = (buscador.*algoritmo)(origen, destino);
        const auto fin = std::chrono::steady_clock::now();
        total += std::chrono::duration<double, std::milli>(fin - inicio).count();
    }
    return total / REPETICIONES;
}

void experimentos(const std::vector<Representacion>& reps, const Wikipedia& wiki) {
    const std::vector<std::pair<std::string, std::string>> pares = {
        {"Isaac_Newton", "The_Simpsons"},
        {"Easter_Island", "Star_Wars"},
        {"Linux", "Toy_Story"},
        {"Toy_Story", "Linux"},
        {"Google", "Vampire"},
        {"Vampire", "Google"},
        {"Scheme_programming_language", "Black_panther"},
        {"Guitar", "AC_DC"},
        {"Color_Graphics_Adapter", "Computer"},
        {"Chile", "Chile"},
        {"Chile", "Santiago,_Chile"}};  // par 11, elegido por el equipo

    std::printf("par\torigen\tdestino\talgoritmo\trepresentacion\tclics\tms\n");
    const std::vector<std::pair<std::string, Algoritmo>> algoritmos = {
        {"BFS", &Buscador::bfs}, {"DFS", &Buscador::dfs}};

    for (std::size_t p = 0; p < pares.size(); ++p) {
        const int origen = wiki.buscar(pares[p].first);
        const int destino = wiki.buscar(pares[p].second);
        if (origen == -1 || destino == -1) {
            std::cerr << "Par " << p + 1 << ": artículo inexistente\n";
            continue;
        }
        for (const auto& algoritmo : algoritmos) {
            for (const auto& rep : reps) {
                const Buscador buscador(*rep.grafo);
                std::vector<int> camino;
                const double ms =
                    medir(buscador, algoritmo.second, origen, destino, camino);
                const int clics = static_cast<int>(camino.size()) - 1;  // -1: sin camino
                std::printf("%zu\t%s\t%s\t%s\t%s\t%d\t%.4f\n", p + 1,
                            pares[p].first.c_str(), pares[p].second.c_str(),
                            algoritmo.first.c_str(), rep.nombre.c_str(), clics, ms);
            }
        }
    }
}

}  // namespace

int main(int argc, char* argv[]) {
    const std::string modo = argc > 1 ? argv[1] : "todas";
    if (modo != "todas" && modo != "matriz" && modo != "lista" &&
        modo != "arcos" && modo != "ninguno" && modo != "experimentos") {
        std::cerr << "Modo no válido. Use: matriz, lista, arcos, ninguno o experimentos\n";
        return 1;
    }

    try {
        Wikipedia wiki;
        wiki.cargarArticulos("articulos.txt");
        const int n = wiki.cantidad();
        const bool todas = modo == "todas" || modo == "experimentos";

        std::vector<Representacion> reps;
        if (todas || modo == "matriz")
            reps.push_back({"matriz", std::make_unique<MatrizAdyacencia>(n)});
        if (todas || modo == "lista")
            reps.push_back({"lista", std::make_unique<ListaAdyacencia>(n)});
        if (todas || modo == "arcos")
            reps.push_back({"arcos", std::make_unique<ListaArcos>(n)});

        std::vector<Grafo*> grafos;
        for (const auto& rep : reps) grafos.push_back(rep.grafo.get());
        wiki.cargarEnlaces("enlaces.txt", grafos);

        if (modo == "experimentos") {
            experimentos(reps, wiki);
        } else if (modo == "ninguno") {
            std::cout << "Sin grafo. Mida la memoria y presione Enter para salir."
                      << std::endl;
            std::cin.get();
        } else {
            // Con las tres construidas se consulta con la lista de adyacencia.
            consultar(*reps[modo == "todas" ? 1 : 0].grafo, wiki);
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
