#ifndef WIKIPEDIA_H
#define WIKIPEDIA_H
#include <string>
#include <unordered_map>
#include <vector>
#include "Grafo.h"
// traduce entre nombres de artiiculos y numeros de vertice | lee los archivos
class Wikipedia {
public:
    // leee un articulo por linea tira std::runtime_error si falla
    void cargarArticulos(const std::string& ruta);
    // lee los enlaces y los agrega a todos los grafos entregados con la lista vacía solo se leen, no se guarda
    void cargarEnlaces(const std::string& ruta, const std::vector<Grafo*>& grafos) const;
    int cantidad() const { return static_cast<int>(nombres_.size()); }
    int buscar(const std::string& nombre) const;  // -1 si no existe
    const std::string& nombre(int id) const { return nombres_[id]; }
private:
    std::vector<std::string> nombres_;
    std::unordered_map<std::string, int> ids_;
};
#endif