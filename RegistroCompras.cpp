#include "RegistroCompras.h"

#include <cctype>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <system_error>

namespace {
    constexpr int anchoProducto = 14;
}

// El archivo usa nombres en inglés con la inicial en mayúscula.
std::string RegistroCompras::normalizar(std::string producto) {
    for (char& letra : producto) {
        letra = static_cast<char>(std::tolower(static_cast<unsigned char>(letra)));
    }
    if (!producto.empty()) {
        producto.front() = static_cast<char>(
            std::toupper(static_cast<unsigned char>(producto.front())));
    }
    return producto;
}

void RegistroCompras::cargar(const std::string& archivo) {
    std::ifstream entrada(archivo);
    if (!entrada) {
        throw std::runtime_error("No se pudo abrir " + archivo + ".");
    }

    // Solo sustituimos el registro anterior cuando termina bien la lectura.
    std::map<std::string, std::size_t> recuento;
    std::size_t compras = 0;
    std::string producto;
    while (entrada >> producto) {
        // Algunos editores de Windows añaden una marca UTF-8 al inicio del TXT.
        if (compras == 0 && producto.compare(0, 3, "\xEF\xBB\xBF") == 0) {
            producto.erase(0, 3);
            if (producto.empty()) {
                continue;
            }
        }
        ++recuento[normalizar(producto)];
        ++compras;
    }

    if (entrada.bad() || !entrada.eof()) {
        throw std::runtime_error("No se pudo terminar de leer " + archivo + ".");
    }
    if (recuento.empty()) {
        throw std::runtime_error("El archivo de compras está vacío.");
    }

    frecuencias.swap(recuento);
    total = compras;
}

void RegistroCompras::guardarCopia(const std::string& archivo) const {
    // Conservamos la última copia si falla la escritura de la nueva.
    const std::string temporal = archivo + ".tmp";
    std::ofstream copia(temporal);
    if (!copia) {
        throw std::runtime_error("No se pudo crear " + temporal + ".");
    }
    for (const auto& [producto, cantidad] : frecuencias) {
        copia << producto << ' ' << cantidad << '\n';
    }
    copia.close();

    std::error_code error;
    if (copia) {
        std::filesystem::rename(temporal, archivo, error);
    }
    if (!copia || error) {
        std::filesystem::remove(temporal, error);
        throw std::runtime_error("No se pudo guardar " + archivo + ".");
    }
}

std::size_t RegistroCompras::frecuencia(const std::string& producto) const {
    // find evita que una búsqueda sin resultados añada un producto al mapa.
    const auto posicion = frecuencias.find(normalizar(producto));
    return posicion == frecuencias.end() ? 0 : posicion->second;
}

std::size_t RegistroCompras::totalCompras() const {
    return total;
}

std::size_t RegistroCompras::productosDistintos() const {
    return frecuencias.size();
}

void RegistroCompras::mostrarLista(std::ostream& salida) const {
    salida << "\nProducto       Compras\n"
           << "----------------------\n";
    for (const auto& [producto, cantidad] : frecuencias) {
        salida << std::left << std::setw(anchoProducto) << producto
               << ' ' << std::right << std::setw(7) << cantidad << '\n';
    }
}

void RegistroCompras::mostrarHistograma(std::ostream& salida) const {
    salida << "\nHistograma (* = 1 compra)\n"
           << "-------------------------\n";
    for (const auto& [producto, cantidad] : frecuencias) {
        salida << std::left << std::setw(anchoProducto) << producto
               << ' ' << std::string(cantidad, '*') << '\n';
    }
    salida << std::right;
}
