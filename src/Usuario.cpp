#include "../include/Usuario.h"
#include <sstream>
#include <iomanip>
#include <vector>

Usuario::Usuario()
    : id(0), username(""), passwordHash(""), nombreCompleto(""), rol("RECEPCION"), activo(true) {}

Usuario::Usuario(int id, const std::string& username, const std::string& passwordHash,
                 const std::string& nombreCompleto, const std::string& rol, bool activo)
    : id(id), username(username), passwordHash(passwordHash),
      nombreCompleto(nombreCompleto), rol(rol), activo(activo) {}

Usuario::~Usuario() {}

int Usuario::getId() const { return id; }
void Usuario::setId(int nuevoId) { id = nuevoId; }

std::string Usuario::getUsername() const { return username; }
void Usuario::setUsername(const std::string& nuevoUser) { username = nuevoUser; }

std::string Usuario::getPasswordHash() const { return passwordHash; }
void Usuario::setPasswordHash(const std::string& nuevoHash) { passwordHash = nuevoHash; }

std::string Usuario::getNombreCompleto() const { return nombreCompleto; }
void Usuario::setNombreCompleto(const std::string& nuevoNombre) { nombreCompleto = nuevoNombre; }

std::string Usuario::getRol() const { return rol; }
void Usuario::setRol(const std::string& nuevoRol) { rol = nuevoRol; }

bool Usuario::isActivo() const { return activo; }
void Usuario::setActivo(bool estado) { activo = estado; }

// Algoritmo hash sencillo (metodo DJB2) con texto fijo ("sal") para no guardar
// la contrasena en texto legible dentro del archivo data/usuarios.txt.
std::string Usuario::calcularHash(const std::string& clavePlana) {
    std::string textoConSal = "CLINICA_CENTRAL_2026_" + clavePlana;
    unsigned long hash = 5381;

    for (size_t i = 0; i < textoConSal.length(); ++i) {
        unsigned char c = static_cast<unsigned char>(textoConSal[i]);
        hash = (hash * 33) + c;
    }

    std::ostringstream salida;
    salida << std::uppercase << std::hex << std::setfill('0') << std::setw(8) << hash;
    return salida.str();
}

bool Usuario::verificarContrasena(const std::string& clavePlana) const {
    return calcularHash(clavePlana) == passwordHash;
}

std::string Usuario::toLineaArchivo() const {
    // Formato delimitado por '|': id|username|passwordHash|nombreCompleto|rol|activo
    std::ostringstream ss;
    ss << id << "|" << username << "|" << passwordHash << "|"
       << nombreCompleto << "|" << rol << "|" << (activo ? "1" : "0");
    return ss.str();
}

Usuario Usuario::fromLineaArchivo(const std::string& linea) {
    std::stringstream ss(linea);
    std::string item;
    std::vector<std::string> campos;

    while (std::getline(ss, item, '|')) {
        if (!item.empty() && item.back() == '\r') item.pop_back();
        campos.push_back(item);
    }
    if (campos.size() < 6) {
        return Usuario();
    }
    try {
        int idLeido = std::stoi(campos[0]);
        bool act = (campos[5] == "1");
        return Usuario(idLeido, campos[1], campos[2], campos[3], campos[4], act);
    } catch (...) {
        return Usuario();
    }
}
