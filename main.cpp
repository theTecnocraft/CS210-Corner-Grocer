// Francis Joseph Anton Giler
// CS 210ES - Proyecto III. Seguimiento de compras de Corner Grocer.

#include "RegistroCompras.h"

#include <algorithm>
#include <cctype>
#include <exception>
#include <iostream>
#include <sstream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {
    constexpr char archivoCompras[] = "CS210_Project_Three_Input_File.txt";
    constexpr char archivoCopia[] = "frequency.dat";

    void mostrarMenu() {
        std::cout << "\n1. Buscar un producto\n"
                  << "2. Ver las frecuencias\n"
                  << "3. Ver el histograma\n"
                  << "4. Salir\n"
                  << "Elige una opción: ";
    }

    // Leer la línea completa evita aceptar entradas como "2abc" o "1 3".
    std::string leerPalabra() {
        std::string linea;
        std::getline(std::cin, linea);
        std::istringstream palabras(linea);
        std::string palabra;
        std::string sobrante;
        if (!(palabras >> palabra) || palabras >> sobrante) {
            return {};
        }
        return palabra;
    }

    void buscarProducto(const RegistroCompras& registro) {
        while (std::cin) {
            std::cout << "Producto: ";
            const std::string producto = leerPalabra();
            if (!std::cin) {
                return;
            }

            // En este registro cada nombre es una palabra en inglés.
            if (producto.empty() || !std::all_of(producto.begin(), producto.end(),
                    [](unsigned char letra) { return std::isalpha(letra) != 0; })) {
                std::cout << "Escribe un solo producto, sin números ni símbolos.\n";
                continue;
            }

            const auto cantidad = registro.frecuencia(producto);
            std::cout << "Frecuencia: " << cantidad << '\n';
            if (cantidad == 0) {
                std::cout << "Ese producto no figura en el registro.\n";
            }
            return;
        }
    }

    void ejecutarMenu(const RegistroCompras& registro) {
        while (std::cin) {
            mostrarMenu();
            const std::string opcion = leerPalabra();
            if (!std::cin) {
                return;
            }
            if (opcion == "1") {
                buscarProducto(registro);
            } else if (opcion == "2") {
                registro.mostrarLista(std::cout);
            } else if (opcion == "3") {
                registro.mostrarHistograma(std::cout);
            } else if (opcion == "4") {
                std::cout << "Programa finalizado.\n";
                return;
            } else {
                std::cout << "Opción no válida. Elige un número del 1 al 4.\n";
            }
        }
    }

    int iniciar() {
        try {
            RegistroCompras registro;
            registro.cargar(archivoCompras);
            registro.guardarCopia(archivoCopia);

            std::cout << "Corner Grocer\n"
                      << registro.totalCompras() << " compras de "
                      << registro.productosDistintos() << " productos\n"
                      << "Copia en " << archivoCopia << '\n';
            ejecutarMenu(registro);
            return 0;
        } catch (const std::exception& error) {
            std::cerr << "Error: " << error.what() << '\n';
            return 1;
        }
    }
}

int main() {
#ifdef _WIN32
    // Mostrar las tildes en la consola sin cambiar su configuración al salir.
    const UINT paginaAnterior = GetConsoleOutputCP();
    SetConsoleOutputCP(CP_UTF8);
#endif

    const int resultado = iniciar();

#ifdef _WIN32
    if (paginaAnterior != 0) {
        SetConsoleOutputCP(paginaAnterior);
    }
#endif
    return resultado;
}
