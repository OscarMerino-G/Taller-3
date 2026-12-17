#ifndef GRAFO_H
#define GRAFO_H

#include <cstdint>
#include <utility>
#include <vector>

// grafo dirigido con vertices numerados de 0 a n-1
// herencia para BFS | DFS cada representacion define como se guarda y como se obtienen los vecinso
class Grafo {
public:
    explicit Grafo(int n) : n_(n) {}
    virtual ~Grafo() = default;

    int cantidadVertices() const { return n_; }

    // Agregaa arco origen -> destino
    virtual void agregarArco(int origen, int destino) = 0;

    //  "salida" los vértices a los que apunta u
    virtual void obtenerVecinos(int u, std::vector<int>& salida) const = 0;

protected:
    int n_;
};

// matriz de n x n celdas 
class MatrizAdyacencia : public Grafo {
public:
    explicit MatrizAdyacencia(int n);
    void agregarArco(int origen, int destino) override;
    void obtenerVecinos(int u, std::vector<int>& salida) const override;

private:
    std::vector<std::uint8_t> celdas_;  // fila u  columna v: u*n + v
};

// vector de destinos por vertice
class ListaAdyacencia : public Grafo {
public:
    explicit ListaAdyacencia(int n);
    void agregarArco(int origen, int destino) override;
    void obtenerVecinos(int u, std::vector<int>& salida) const override;

private:
    std::vector<std::vector<int>> listas_;
};

// 1 vector de pares (origen, destino)
class ListaArcos : public Grafo {
public:
    explicit ListaArcos(int n) : Grafo(n) {}
    void agregarArco(int origen, int destino) override;
    void obtenerVecinos(int u, std::vector<int>& salida) const override;

private:
    std::vector<std::pair<int, int>> arcos_;
};

#endif
