#ifndef MEDICO_H
#define MEDICO_H

#include "Persona.h"
#include <string>

// Avisamos al compilador que estas clases existen mas adelante
class Turno;
class Paciente;

// =========================================================================
// PUNTO 1 - POO: Entidad principal Medico (hereda de Persona + funcion friend)
// =========================================================================
// Clase Medico: hereda de Persona y agrega matricula y especialidad
class Medico : public Persona {
private:
    std::string matricula;
    std::string especialidad;

public:
    Medico();
    Medico(int id, const std::string& dni, const std::string& nombre,
           const std::string& apellido, int edad, const std::string& telefono,
           const std::string& matricula, const std::string& especialidad,
           bool activo = true);
    virtual ~Medico();

    // Muestra los datos del medico en pantalla
    void mostrarDatos() const override;

    std::string getMatricula() const;
    void setMatricula(const std::string& nuevaMatricula);

    std::string getEspecialidad() const;
    void setEspecialidad(const std::string& nuevaEsp);

    // Funcion amiga para poder armar el ticket leyendo los datos privados directamente
    friend void generarComprobanteTurno(const Turno& t, const Medico& m, const Paciente& p);

    // Funciones para guardar y leer el medico desde una linea de texto
    std::string toLineaArchivo() const;
    static Medico fromLineaArchivo(const std::string& linea);
};

#endif // MEDICO_H
