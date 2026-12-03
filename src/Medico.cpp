#include "../include/Medico.h"
#include "../include/Colores.h"
#include <iostream>
#include <sstream>
#include <vector>

Medico::Medico()
    : Persona(), matricula(""), especialidad("") {}

Medico::Medico(int id, const std::string& dni, const std::string& nombre,
               const std::string& apellido, int edad, const std::string& telefono,
               const std::string& matricula, const std::string& especialidad,
               bool activo)
    : Persona(id, dni, nombre, apellido, edad, telefono, activo),
      matricula(matricula), especialidad(especialidad) {}

Medico::~Medico() {}

void Medico::mostrarDatos() const {
    using namespace Colores;
    const size_t W = 74;
    std::string estadoStr = activo
        ? (VERDE + "● ACTIVO (Habilitado)" + RESET)
        : (ROJO + "○ BAJA LOGICA (Inactivo)" + RESET);

    std::cout << "  " << TURQUESA << "┌" << repetir("─", W) << "┐" << RESET << "\n";
    std::cout << "  " << TURQUESA << "│ " << RESET << CIAN << NEGRITA
              << padDerecha("✚ FICHA PROFESIONAL  •  ID #" + std::to_string(id), W - 2)
              << RESET << TURQUESA << " │" << RESET << "\n";
    std::cout << "  " << TURQUESA << "├" << repetir("─", W) << "┤" << RESET << "\n";
    std::cout << "  " << TURQUESA << "│ " << RESET << GRIS << "Profesional  : " << RESET << BLANCO
              << padDerecha("Dr/a. " + apellido + ", " + nombre + " (" + std::to_string(edad) + " anos)", W - 17) << RESET << TURQUESA << " │" << RESET << "\n";
    std::cout << "  " << TURQUESA << "│ " << RESET << GRIS << "DNI          : " << RESET
              << padDerecha(dni + "    |    Matricula: " + matricula, W - 17) << TURQUESA << " │" << RESET << "\n";
    std::cout << "  " << TURQUESA << "│ " << RESET << GRIS << "Especialidad : " << RESET << AZUL
              << padDerecha(especialidad, W - 17) << RESET << TURQUESA << " │" << RESET << "\n";
    std::cout << "  " << TURQUESA << "│ " << RESET << GRIS << "Telefono     : " << RESET
              << padDerecha(telefono, W - 17) << TURQUESA << " │" << RESET << "\n";
    std::cout << "  " << TURQUESA << "│ " << RESET << GRIS << "Estado       : " << RESET
              << padDerecha(estadoStr, W - 17) << TURQUESA << " │" << RESET << "\n";
    std::cout << "  " << TURQUESA << "└" << repetir("─", W) << "┘" << RESET << "\n";
}

std::string Medico::getMatricula() const {
    return matricula;
}

void Medico::setMatricula(const std::string& nuevaMatricula) {
    matricula = nuevaMatricula;
}

std::string Medico::getEspecialidad() const {
    return especialidad;
}

void Medico::setEspecialidad(const std::string& nuevaEsp) {
    especialidad = nuevaEsp;
}

// =========================================================================
// PUNTO 2 - PERSISTENCIA EN ARCHIVOS (Guardar y leer Medico en medicos.txt)
// =========================================================================
std::string Medico::toLineaArchivo() const {
    // Junta todos los datos del medico separados por '|' para guardarlo en una linea del txt
    std::stringstream ss;
    ss << id << "|" << dni << "|" << nombre << "|" << apellido << "|" << edad << "|"
       << telefono << "|" << matricula << "|" << especialidad << "|" << (activo ? "1" : "0");
    return ss.str();
}

Medico Medico::fromLineaArchivo(const std::string& linea) {
    std::stringstream ss(linea);
    std::string item;
    std::vector<std::string> campos;
    while (std::getline(ss, item, '|')) {
        if (!item.empty() && item.back() == '\r') item.pop_back();
        campos.push_back(item);
    }
    try {
        if (campos.size() >= 9) {
            int idLeido = std::stoi(campos[0]);
            int edadLeida = std::stoi(campos[4]);
            bool act = (campos[8] == "1");
            return Medico(idLeido, campos[1], campos[2], campos[3], edadLeida, campos[5], campos[6], campos[7], act);
        }
        // Si el archivo era viejo sin columna edad, lo cargamos igual con 35 por defecto
        if (campos.size() == 8) {
            int idLeido = std::stoi(campos[0]);
            bool act = (campos[7] == "1");
            return Medico(idLeido, campos[1], campos[2], campos[3], 35, campos[4], campos[5], campos[6], act);
        }
    } catch (...) {
    }
    return Medico();
}
