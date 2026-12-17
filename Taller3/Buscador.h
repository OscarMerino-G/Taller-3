#ifndef BUSCADOR_H
#define BUSCADOR_H

#include <vector>

#include "Grafo.h"

// bsquedas sobre cualquier representacion del grafo
// Ambas devuelven el camino origen..destino o n vector vacío si no existe
class Buscador {
public:
    explicit Buscador(const Grafo& grafo) : grafo_(grafo) {}

    std::vector<int> bfs(int origen, int destino) const;
    std::vector<int> dfs(int origen, int destino) const;

private:
    bool visitar(int u, int destino, std::vector<int>& padre) const;
    static std::vector<int> reconstruir(int destino, const std::vector<int>& padre);

    const Grafo& grafo_;
};

#endif
