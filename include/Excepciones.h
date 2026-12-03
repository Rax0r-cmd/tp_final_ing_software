#ifndef EXCEPCIONES_H
#define EXCEPCIONES_H

#include <exception>
#include <string>

// =========================================================================
// PUNTO 6 - EXCEPCIONES PROPIAS (Heredan de std::exception para try/catch)
// =========================================================================
// Clase base para los errores propios del programa
// Hereda de std::exception para poder atraparlos con try y catch
class ClinicaException : public std::exception {
protected:
    std::string mensaje;
public:
    explicit ClinicaException(const std::string& msg) : mensaje(msg) {}
    virtual const char* what() const noexcept override {
        return mensaje.c_str();
    }
};

// Error cuando alguien quiere sacar un turno en una fecha y hora que ya esta ocupada
class TurnoOcupadoException : public ClinicaException {
public:
    explicit TurnoOcupadoException(const std::string& msg = "El profesional o paciente ya cuenta con un turno asignado en ese horario.")
        : ClinicaException(msg) {}
};

// Error cuando buscamos un medico, paciente, turno o usuario y no existe
class EntidadNoEncontradaException : public ClinicaException {
public:
    explicit EntidadNoEncontradaException(const std::string& msg = "La entidad buscada no existe en el sistema.")
        : ClinicaException(msg) {}
};

// Error cuando se ingresa algun dato mal escrito o que no sirve
class DatoInvalidoException : public ClinicaException {
public:
    explicit DatoInvalidoException(const std::string& msg = "El dato ingresado es invalido.")
        : ClinicaException(msg) {}
};

// Error cuando falla abrir, leer o guardar un archivo txt/dat
class ArchivoException : public ClinicaException {
public:
    explicit ArchivoException(const std::string& msg = "Ocurrio un error al operar con el archivo de persistencia.")
        : ClinicaException(msg) {}
};

// Error cuando se rompe alguna regla de la clinica (por ejemplo dar turno a alguien dado de baja)
class ReglaNegocioException : public ClinicaException {
public:
    explicit ReglaNegocioException(const std::string& msg = "Operacion rechazada por regla de negocio.")
        : ClinicaException(msg) {}
};

// Error cuando el usuario o la contrasena estan mal o la cuenta esta desactivada
class AutenticacionException : public ClinicaException {
public:
    explicit AutenticacionException(const std::string& msg = "Credenciales invalidas o acceso denegado.")
        : ClinicaException(msg) {}
};

#endif // EXCEPCIONES_H
