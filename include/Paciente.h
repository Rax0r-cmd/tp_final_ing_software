#ifndef PACIENTE_H
#define PACIENTE_H

#include "Persona.h"
#include <string>

// Avisamos que estas clases existen mas adelante
class Turno;
class Medico;

// =========================================================================
// PUNTO 1 - POO: Entidad principal Paciente (hereda de Persona + funcion friend)
// =========================================================================
// Clase Paciente: hereda de Persona y suma obra social y numero de afiliado
class Paciente : public Persona {
private:
    std::string obraSocial;
    std::string numeroAfiliado;

public:
    Paciente();
    Paciente(int id, const std::string& dni, const std::string& nombre,
             const std::string& apellido, int edad, const std::string& telefono,
             const std::string& obraSocial, const std::string& numeroAfiliado,
             bool activo = true);
    virtual ~Paciente();

    // Muestra los datos del paciente en pantalla
    void mostrarDatos() const override;

    std::string getObraSocial() const;
    void setObraSocial(const std::string& nuevaOS);

    std::string getNumeroAfiliado() const;
    void setNumeroAfiliado(const std::string& nuevoNro);

    // Funcion amiga para armar el comprobante del turno leyendo los atributos privados
    friend void generarComprobanteTurno(const Turno& t, const Medico& m, const Paciente& p);

    // Funciones para pasar el paciente a texto y volverlo a leer del archivo
    std::string toLineaArchivo() const;
    static Paciente fromLineaArchivo(const std::string& linea);
};

#endif // PACIENTE_H
