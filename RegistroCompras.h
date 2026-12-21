#pragma once

#include <cstddef>
#include <iosfwd>
#include <map>
#include <string>

class RegistroCompras {
public:
    void cargar(const std::string& archivo);
    void guardarCopia(const std::string& archivo) const;

    std::size_t frecuencia(const std::string& producto) const;
    std::size_t totalCompras() const;
    std::size_t productosDistintos() const;
    void mostrarLista(std::ostream& salida) const;
    void mostrarHistograma(std::ostream& salida) const;

private:
    // Cada producto tiene una sola entrada y el mapa mantiene el orden alfabético.
    std::map<std::string, std::size_t> frecuencias;
    std::size_t total = 0;

    static std::string normalizar(std::string producto);
};
