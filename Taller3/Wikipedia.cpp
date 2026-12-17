#include "Wikipedia.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

void Wikipedia::cargarArticulos(const std::string& ruta) {
    std::ifstream archivo(ruta);
    if (!archivo) throw std::runtime_error("No se pudo abrir " + ruta);

    std::string linea;
    while (std::getline(archivo, linea)) {
        std::istringstream flujo(linea);  // descarta '\r' y espacios
        std::string articulo;
        if (!(flujo >> articulo)) continue;
        if (ids_.emplace(articulo, cantidad()).second) nombres_.push_back(articulo);
    }
    if (nombres_.empty()) throw std::runtime_error(ruta + " está vacío");
}

void Wikipedia::cargarEnlaces(const std::string& ruta,
                              const std::vector<Grafo*>& grafos) const {
    std::ifstream archivo(ruta);
    if (!archivo) throw std::runtime_error("No se pudo abrir " + ruta);

    std::string origen, destino;
    while (archivo >> origen >> destino) {
        const int u = buscar(origen);
        const int v = buscar(destino);
        if (u == -1 || v == -1) {
            throw std::runtime_error("Enlace con artículo desconocido: " +
                                     origen + " " + destino);
        }
        for (Grafo* grafo : grafos) grafo->agregarArco(u, v);
    }
}

int Wikipedia::buscar(const std::string& nombre) const {
    const auto it = ids_.find(nombre);
    return it == ids_.end() ? -1 : it->second;
}
