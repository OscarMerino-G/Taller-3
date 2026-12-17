#include "Grafo.h"

#include <cstddef>

MatrizAdyacencia::MatrizAdyacencia(int n)
    : Grafo(n), celdas_(static_cast<std::size_t>(n) * n, 0) {}

void MatrizAdyacencia::agregarArco(int origen, int destino) {
    celdas_[static_cast<std::size_t>(origen) * n_ + destino] = 1;
}

void MatrizAdyacencia::obtenerVecinos(int u, std::vector<int>& salida) const {
    salida.clear();
    const std::size_t inicio = static_cast<std::size_t>(u) * n_;
    for (int v = 0; v < n_; ++v) {
        if (celdas_[inicio + v]) salida.push_back(v);
    }
}

ListaAdyacencia::ListaAdyacencia(int n) : Grafo(n), listas_(n) {}

void ListaAdyacencia::agregarArco(int origen, int destino) {
    listas_[origen].push_back(destino);
}

void ListaAdyacencia::obtenerVecinos(int u, std::vector<int>& salida) const {
    salida = listas_[u];
}

void ListaArcos::agregarArco(int origen, int destino) {
    arcos_.emplace_back(origen, destino);
}

void ListaArcos::obtenerVecinos(int u, std::vector<int>& salida) const {
    salida.clear();
    for (const auto& arco : arcos_) {
        if (arco.first == u) salida.push_back(arco.second);
    }
}
