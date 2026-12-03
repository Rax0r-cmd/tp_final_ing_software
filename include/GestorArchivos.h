#ifndef GESTOR_ARCHIVOS_H
#define GESTOR_ARCHIVOS_H

#include <string>
#include <vector>
#include <fstream>
#include "Excepciones.h"

// Template de funcion reutilizable (tema 16 - Templates):
// Busca cualquier entidad por ID dentro de un vector y devuelve un puntero al objeto o nullptr.
template <typename T>
T* buscarElementoPorId(std::vector<T>& lista, int idBuscado) {
    for (size_t i = 0; i < lista.size(); ++i) {
        if (lista[i].getId() == idBuscado) {
            return &lista[i];
        }
    }
    return nullptr;
}

// Template de clase reutilizable (tema 17 - Templates de clases):
// Persiste cualquier entidad que implemente toLineaArchivo() y fromLineaArchivo().
template <typename T>
class GestorArchivos {
public:
    // Guarda una lista completa en el archivo especificado
    static void guardar(const std::string& ruta, const std::vector<T>& items) {
        std::ofstream archivo(ruta, std::ios::out | std::ios::trunc);
        if (!archivo.is_open()) {
            throw ArchivoException("No se pudo abrir el archivo para escritura: " + ruta);
        }

        for (size_t i = 0; i < items.size(); ++i) {
            archivo << items[i].toLineaArchivo() << "\n";
        }

        archivo.close();
    }

    // Carga los elementos desde el archivo. Si no existe todavia, intenta crearlo vacio.
    static void cargar(const std::string& ruta, std::vector<T>& items) {
        items.clear();
        std::ifstream archivo(ruta, std::ios::in);
        if (!archivo.is_open()) {
            std::ofstream nuevo(ruta);
            if (!nuevo.is_open()) {
                throw ArchivoException("No se pudo crear ni leer el archivo: " + ruta);
            }
            nuevo.close();
            return;
        }

        std::string linea;
        while (std::getline(archivo, linea)) {
            if (!linea.empty() && linea.back() == '\r') {
                linea.pop_back();
            }
            if (linea.empty()) continue;
            T item = T::fromLineaArchivo(linea);
            items.push_back(item);
        }

        archivo.close();
    }
};

#endif // GESTOR_ARCHIVOS_H
