#include "../include/Turno.h"
#include "../include/Medico.h"
#include "../include/Paciente.h"
#include "../include/Colores.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <vector>

Turno::Turno()
    : idTurno(0), idMedico(0), idPaciente(0), fecha(""), hora(""), motivo(""), estado("PENDIENTE") {}

Turno::Turno(int idTurno, int idMedico, int idPaciente, const std::string& fecha,
             const std::string& hora, const std::string& motivo, const std::string& estado)
    : idTurno(idTurno), idMedico(idMedico), idPaciente(idPaciente),
      fecha(fecha), hora(hora), motivo(motivo), estado(estado) {}

Turno::~Turno() {}

int Turno::getIdTurno() const { return idTurno; }
void Turno::setIdTurno(int nuevoId) { idTurno = nuevoId; }

int Turno::getIdMedico() const { return idMedico; }
void Turno::setIdMedico(int nuevoIdMed) { idMedico = nuevoIdMed; }

int Turno::getIdPaciente() const { return idPaciente; }
void Turno::setIdPaciente(int nuevoIdPac) { idPaciente = nuevoIdPac; }

std::string Turno::getFecha() const { return fecha; }
void Turno::setFecha(const std::string& nuevaFecha) { fecha = nuevaFecha; }

std::string Turno::getHora() const { return hora; }
void Turno::setHora(const std::string& nuevaHora) { hora = nuevaHora; }

std::string Turno::getMotivo() const { return motivo; }
void Turno::setMotivo(const std::string& nuevoMotivo) { motivo = nuevoMotivo; }

std::string Turno::getEstado() const { return estado; }
void Turno::setEstado(const std::string& nuevoEstado) { estado = nuevoEstado; }

// Da vuelta la fecha a AAAAMMDD y le pega la hora para poder ordenar turnos de menor a mayor
std::string Turno::getClaveCronologica() const {
    if (fecha.length() >= 10 && hora.length() >= 5) {
        std::string dia = fecha.substr(0, 2);
        std::string mes = fecha.substr(3, 2);
        std::string anio = fecha.substr(6, 4);
        std::string hh = hora.substr(0, 2);
        std::string mm = hora.substr(3, 2);
        return anio + mes + dia + "_" + hh + mm + "_" + std::to_string(idTurno);
    }
    return fecha + "_" + hora + "_" + std::to_string(idTurno);
}

// =========================================================================
// PUNTO 1 - POO: Sobrecarga de operadores (==, < y <<)
// =========================================================================
// Operador == para ver si dos turnos son el mismo o se pisan con el mismo medico y horario
bool Turno::operator==(const Turno& otro) const {
    if (this->idTurno != 0 && otro.idTurno != 0 && this->idTurno == otro.idTurno) {
        return true;
    }
    if (this->idMedico == otro.idMedico &&
        this->fecha == otro.fecha &&
        this->hora == otro.hora &&
        this->estado != "CANCELADO" && otro.estado != "CANCELADO") {
        return true;
    }
    return false;
}

// Operador < para que el arbol sepa si un turno va antes o despues que otro
bool Turno::operator<(const Turno& otro) const {
    return this->getClaveCronologica() < otro.getClaveCronologica();
}

// Operador << para poder imprimir un turno rapido con cout
std::ostream& operator<<(std::ostream& os, const Turno& t) {
    os << "[Turno #" << t.idTurno << "] "
       << t.fecha << " " << t.hora << " hs"
       << " | Medico ID: " << t.idMedico
       << " | Paciente ID: " << t.idPaciente
       << " | Estado: " << t.estado
       << " | Motivo: " << t.motivo;
    return os;
}

// =========================================================================
// PUNTO 1 - POO: Funcion friend justificada (lee datos privados de 3 clases)
// =========================================================================
// Funcion amiga: arma el comprobante leyendo directo los datos privados del turno, medico y paciente
void generarComprobanteTurno(const Turno& t, const Medico& m, const Paciente& p) {
    using namespace Colores;
    const size_t W = 68;

    std::string colEst = AMARILLO;
    std::string iconoEst = "◔ ";
    if (t.estado == "ATENDIDO") { colEst = VERDE; iconoEst = "✓ "; }
    else if (t.estado == "CANCELADO") { colEst = ROJO; iconoEst = "✕ "; }

    std::cout << "\n";
    std::cout << "  " << CIAN << "╔" << repetir("═", W) << "╗" << RESET << "\n";
    std::cout << "  " << CIAN << "║" << RESET << BG_HEADER
              << padCentrar("✚  CLINICA CENTRAL  •  COMPROBANTE OFICIAL DE TURNO", W)
              << RESET << CIAN << "║" << RESET << "\n";
    std::cout << "  " << CIAN << "╠" << repetir("═", W) << "╣" << RESET << "\n";

    std::cout << "  " << CIAN << "║ " << RESET << GRIS << "Nro de Turno   : " << RESET << BLANCO
              << padDerecha("#" + std::to_string(t.idTurno), W - 19) << RESET << CIAN << " ║" << RESET << "\n";
    std::cout << "  " << CIAN << "║ " << RESET << GRIS << "Fecha y Hora   : " << RESET << BLANCO
              << padDerecha(t.fecha + " a las " + t.hora + " hs", W - 19) << RESET << CIAN << " ║" << RESET << "\n";
    std::cout << "  " << CIAN << "║ " << RESET << GRIS << "Estado Actual  : " << RESET << colEst
              << padDerecha(iconoEst + t.estado, W - 19) << RESET << CIAN << " ║" << RESET << "\n";
    std::cout << "  " << CIAN << "║ " << RESET << GRIS << "Motivo         : " << RESET
              << padDerecha(t.motivo, W - 19) << CIAN << " ║" << RESET << "\n";

    std::cout << "  " << CIAN << "╟" << repetir("─", W) << "╢" << RESET << "\n";
    std::cout << "  " << CIAN << "║ " << RESET << AMARILLO << NEGRITA
              << padDerecha("ATENCION MEDICA", W - 2) << RESET << CIAN << " ║" << RESET << "\n";
    std::cout << "  " << CIAN << "║ " << RESET << GRIS << "Especialidad   : " << RESET << AZUL << NEGRITA
              << padDerecha(m.especialidad, W - 19) << RESET << CIAN << " ║" << RESET << "\n";
    std::cout << "  " << CIAN << "║ " << RESET << GRIS << "Profesional    : " << RESET << BLANCO
              << padDerecha("Dr/a. " + m.apellido + ", " + m.nombre, W - 19) << RESET << CIAN << " ║" << RESET << "\n";
    std::cout << "  " << CIAN << "║ " << RESET << GRIS << "Matricula      : " << RESET
              << padDerecha(m.matricula, W - 19) << CIAN << " ║" << RESET << "\n";

    std::cout << "  " << CIAN << "╟" << repetir("─", W) << "╢" << RESET << "\n";
    std::cout << "  " << CIAN << "║ " << RESET << AMARILLO << NEGRITA
              << padDerecha("DATOS DEL PACIENTE", W - 2) << RESET << CIAN << " ║" << RESET << "\n";
    std::cout << "  " << CIAN << "║ " << RESET << GRIS << "Paciente       : " << RESET << BLANCO
              << padDerecha(p.apellido + ", " + p.nombre + " (" + std::to_string(p.edad) + " anos)", W - 19) << RESET << CIAN << " ║" << RESET << "\n";
    std::cout << "  " << CIAN << "║ " << RESET << GRIS << "DNI            : " << RESET
              << padDerecha(p.dni, W - 19) << CIAN << " ║" << RESET << "\n";
    std::cout << "  " << CIAN << "║ " << RESET << GRIS << "Cobertura      : " << RESET
              << padDerecha(p.obraSocial + " (Afiliado: " + p.numeroAfiliado + ")", W - 19) << CIAN << " ║" << RESET << "\n";

    std::cout << "  " << CIAN << "╟" << repetir("─", W) << "╢" << RESET << "\n";
    std::cout << "  " << CIAN << "║ " << RESET << GRIS
              << padCentrar("Presentarse 15 minutos antes con DNI y credencial vigente", W - 2)
              << RESET << CIAN << " ║" << RESET << "\n";
    std::cout << "  " << CIAN << "╚" << repetir("═", W) << "╝" << RESET << "\n\n";
}

// =========================================================================
// PUNTO 2 - PERSISTENCIA EN ARCHIVOS (Guardar y leer Turno en turnos.txt)
// =========================================================================
std::string Turno::toLineaArchivo() const {
    // Separa los campos del turno con '|' para escribirlo en turnos.txt
    std::stringstream ss;
    ss << idTurno << "|" << idMedico << "|" << idPaciente << "|"
       << fecha << "|" << hora << "|" << motivo << "|" << estado;
    return ss.str();
}

Turno Turno::fromLineaArchivo(const std::string& linea) {
    std::stringstream ss(linea);
    std::string item;
    std::vector<std::string> campos;
    while (std::getline(ss, item, '|')) {
        if (!item.empty() && item.back() == '\r') item.pop_back();
        campos.push_back(item);
    }
    if (campos.size() < 7) {
        return Turno();
    }
    try {
        int idT = std::stoi(campos[0]);
        int idM = std::stoi(campos[1]);
        int idP = std::stoi(campos[2]);
        return Turno(idT, idM, idP, campos[3], campos[4], campos[5], campos[6]);
    } catch (...) {
        return Turno();
    }
}
