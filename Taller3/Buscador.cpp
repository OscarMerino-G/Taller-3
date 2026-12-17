#include "Buscador.h"

#include <algorithm>
#include <queue>

// si padre[v] == -1 significa que v no se ha visitado
// origen es su propio padre

std::vector<int> Buscador::bfs(int origen, int destino) const {
    std::vector<int> padre(grafo_.cantidadVertices(), -1);
    std::vector<int> vecinos;
    std::queue<int> cola;

    padre[origen] = origen;
    cola.push(origen);

    while (!cola.empty() && padre[destino] == -1) {
        const int u = cola.front();
        cola.pop();
        grafo_.obtenerVecinos(u, vecinos);
        for (int v : vecinos) {
            if (padre[v] != -1) continue;
            padre[v] = u;
            if (v == destino) break;
            cola.push(v);
        }
    }
    return reconstruir(destino, padre);
}

std::vector<int> Buscador::dfs(int origen, int destino) const {
    std::vector<int> padre(grafo_.cantidadVertices(), -1);
    padre[origen] = origen;
    visitar(origen, destino, padre);
    return reconstruir(destino, padre);
}

// DFS rec. la profundidad maxima es la cantidad de ve´rtices.
bool Buscador::visitar(int u, int destino, std::vector<int>& padre) const {
    if (u == destino) return true;

    std::vector<int> vecinos;
    grafo_.obtenerVecinos(u, vecinos);
    for (int v : vecinos) {
        if (padre[v] != -1) continue;
        padre[v] = u;
        if (visitar(v, destino, padre)) return true;
    }
    return false;
}

std::vector<int> Buscador::reconstruir(int destino, const std::vector<int>& padre) {
    std::vector<int> camino;
    if (padre[destino] == -1) return camino;

    int v = destino;
    while (padre[v] != v) {
        camino.push_back(v);
        v = padre[v];
    }
    camino.push_back(v);  // origen
    std::reverse(camino.begin(), camino.end());
    return camino;
}
