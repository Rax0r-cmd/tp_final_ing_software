#ifndef GESTOR_ARCHIVOS_H
#define GESTOR_ARCHIVOS_H

#include <string>
#include <vector>
#include <fstream>
#include "Excepciones.h"

// =========================================================================
// PUNTO 5 - TEMPLATES: Funcion template reutilizable (buscar por ID)
// =========================================================================
// Funcion template para buscar por ID en cualquier vector (medicos, pacientes o usuarios)
template <typename T>
T* buscarElementoPorId(std::vector<T>& lista, int idBuscado) {
    for (size_t i = 0; i < lista.size(); ++i) {
        if (lista[i].getId() == idBuscado) {
            return &lista[i];
        }
    }
    return nullptr;
}

// =========================================================================
// PUNTO 2 - PERSISTENCIA EN ARCHIVOS + PUNTO 5 - TEMPLATES (Clase template)
// =========================================================================
// Clase template para guardar y leer cualquier lista en un archivo de texto sin repetir codigo
template <typename T>
class GestorArchivos {
public:
    // Escribe todos los elementos del vector en el archivo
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

    // Lee el archivo linea por linea y llena el vector. Si el archivo no existe lo crea vacio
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
