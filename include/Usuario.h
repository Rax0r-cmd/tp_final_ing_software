#ifndef USUARIO_H
#define USUARIO_H

#include <string>
#include <cstdint>

// Clase Usuario: guarda las cuentas que pueden entrar al programa con usuario y contrasena
class Usuario {
private:
    int id;
    std::string username;
    std::string passwordHash;
    std::string nombreCompleto;
    std::string rol;   // puede ser ADMINISTRADOR o RECEPCION
    bool activo;

public:
    Usuario();
    Usuario(int id, const std::string& username, const std::string& passwordHash,
            const std::string& nombreCompleto, const std::string& rol, bool activo = true);
    ~Usuario();

    // Getters y setters
    int getId() const;
    void setId(int nuevoId);

    std::string getUsername() const;
    void setUsername(const std::string& nuevoUser);

    std::string getPasswordHash() const;
    void setPasswordHash(const std::string& nuevoHash);

    std::string getNombreCompleto() const;
    void setNombreCompleto(const std::string& nuevoNombre);

    std::string getRol() const;
    void setRol(const std::string& nuevoRol);

    bool isActivo() const;
    void setActivo(bool estado);

    // Mezcla la contrasena para no guardarla tal cual y comprueba si coincide
    static std::string calcularHash(const std::string& clavePlana);
    bool verificarContrasena(const std::string& clavePlana) const;

    // Para guardar y leer usuarios del archivo usando GestorArchivos
    std::string toLineaArchivo() const;
    static Usuario fromLineaArchivo(const std::string& linea);
};

#endif // USUARIO_H
