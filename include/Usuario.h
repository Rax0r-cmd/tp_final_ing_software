#ifndef USUARIO_H
#define USUARIO_H

#include <string>
#include <cstdint>

// Entidad Usuario del sistema: gestiona el acceso autenticado por usuario y contrasena.
// Utiliza hash FNV-1a 64-bit con sal para evitar guardar claves en texto plano en disco.
class Usuario {
private:
    int id;
    std::string username;
    std::string passwordHash;
    std::string nombreCompleto;
    std::string rol;   // "ADMINISTRADOR" o "RECEPCION"
    bool activo;

public:
    Usuario();
    Usuario(int id, const std::string& username, const std::string& passwordHash,
            const std::string& nombreCompleto, const std::string& rol, bool activo = true);
    ~Usuario();

    // Getters y Setters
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

    // Seguridad de contrasenas
    static std::string calcularHash(const std::string& clavePlana);
    bool verificarContrasena(const std::string& clavePlana) const;

    // Persistencia compatible con el template GestorArchivos<T>
    std::string toLineaArchivo() const;
    static Usuario fromLineaArchivo(const std::string& linea);
};

#endif // USUARIO_H
