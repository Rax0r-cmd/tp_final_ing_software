#include "../include/Paciente.h"
#include "../include/Colores.h"
#include <iostream>
#include <sstream>
#include <vector>

Paciente::Paciente() : Persona(), obraSocial(""), numeroAfiliado("") {}

Paciente::Paciente(int id, const std::string &dni, const std::string &nombre,
                   const std::string &apellido, int edad,
                   const std::string &telefono, const std::string &obraSocial,
                   const std::string &numeroAfiliado, bool activo)
    : Persona(id, dni, nombre, apellido, edad, telefono, activo),
      obraSocial(obraSocial), numeroAfiliado(numeroAfiliado) {}

Paciente::~Paciente() {}

void Paciente::mostrarDatos() const {
  using namespace Colores;
  const size_t W = 74;
  std::string estadoStr = activo ? (VERDE + "● ACTIVO (En padron)" + RESET)
                                 : (ROJO + "○ BAJA LOGICA (Inactivo)" + RESET);

  std::cout << "  " << TURQUESA << "┌" << repetir("─", W) << "┐" << RESET
            << "\n";
  std::cout << "  " << TURQUESA << "│ " << RESET << CIAN << NEGRITA
            << padDerecha("✚ FICHA DE PACIENTE  •  ID #" + std::to_string(id),
                          W - 2)
            << RESET << TURQUESA << " │" << RESET << "\n";
  std::cout << "  " << TURQUESA << "├" << repetir("─", W) << "┤" << RESET
            << "\n";
  std::cout << "  " << TURQUESA << "│ " << RESET << GRIS
            << "Paciente     : " << RESET << BLANCO
            << padDerecha(apellido + ", " + nombre + " (" +
                              std::to_string(edad) + " anos)",
                          W - 17)
            << RESET << TURQUESA << " │" << RESET << "\n";
  std::cout << "  " << TURQUESA << "│ " << RESET << GRIS
            << "DNI          : " << RESET
            << padDerecha(dni + "    |    Telefono: " + telefono, W - 17)
            << TURQUESA << " │" << RESET << "\n";
  std::cout << "  " << TURQUESA << "│ " << RESET << GRIS
            << "Cobertura    : " << RESET << AZUL
            << padDerecha(obraSocial + " (Credencial: " + numeroAfiliado + ")",
                          W - 17)
            << RESET << TURQUESA << " │" << RESET << "\n";
  std::cout << "  " << TURQUESA << "│ " << RESET << GRIS
            << "Estado       : " << RESET << padDerecha(estadoStr, W - 17)
            << TURQUESA << " │" << RESET << "\n";
  std::cout << "  " << TURQUESA << "└" << repetir("─", W) << "┘" << RESET
            << "\n";
}

std::string Paciente::getObraSocial() const { return obraSocial; }

void Paciente::setObraSocial(const std::string &nuevaOS) {
  obraSocial = nuevaOS;
}

std::string Paciente::getNumeroAfiliado() const { return numeroAfiliado; }

void Paciente::setNumeroAfiliado(const std::string &nuevoNro) {
  numeroAfiliado = nuevoNro;
}

// =========================================================================
// PUNTO 2 - PERSISTENCIA EN ARCHIVOS (Guardar y leer Paciente en pacientes.txt)
// =========================================================================
std::string Paciente::toLineaArchivo() const {
  // Junta los datos del paciente separados por '|' para guardarlo en el archivo
  std::stringstream ss;
  ss << id << "|" << dni << "|" << nombre << "|" << apellido << "|" << edad
     << "|" << telefono << "|" << obraSocial << "|" << numeroAfiliado << "|"
     << (activo ? "1" : "0");
  return ss.str();
}

Paciente Paciente::fromLineaArchivo(const std::string &linea) {
  std::stringstream ss(linea);
  std::string item;
  std::vector<std::string> campos;
  while (std::getline(ss, item, '|')) {
    if (!item.empty() && item.back() == '\r')
      item.pop_back();
    campos.push_back(item);
  }
  try {
    if (campos.size() >= 9) {
      int idLeido = std::stoi(campos[0]);
      int edadLeida = std::stoi(campos[4]);
      bool act = (campos[8] == "1");
      return Paciente(idLeido, campos[1], campos[2], campos[3], edadLeida,
                      campos[5], campos[6], campos[7], act);
    }
    // Si el archivo era viejo sin columna edad, le ponemos 30 por defecto
    if (campos.size() == 8) {
      int idLeido = std::stoi(campos[0]);
      bool act = (campos[7] == "1");
      return Paciente(idLeido, campos[1], campos[2], campos[3], 30, campos[4],
                      campos[5], campos[6], act);
    }
  } catch (...) {
  }
  return Paciente();
}
