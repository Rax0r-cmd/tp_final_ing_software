#ifndef TURNO_H
#define TURNO_H

#include <string>
#include <iostream>

// Declaramos Medico y Paciente para poder usarlos en la funcion amiga
class Medico;
class Paciente;

// =========================================================================
// PUNTO 1 - POO: Clase relacion Turno (sobrecarga de ==, <, << y funcion friend)
// =========================================================================
// Clase Turno: une a un medico con un paciente en una fecha y hora
class Turno {
private:
    int idTurno;
    int idMedico;
    int idPaciente;
    std::string fecha;   // formato DD/MM/AAAA
    std::string hora;    // formato HH:MM
    std::string motivo;
    std::string estado;  // PENDIENTE, CANCELADO o ATENDIDO

public:
    Turno();
    Turno(int idTurno, int idMedico, int idPaciente, const std::string& fecha, 
          const std::string& hora, const std::string& motivo, 
          const std::string& estado = "PENDIENTE");
    ~Turno();

    // Getters y setters
    int getIdTurno() const;
    void setIdTurno(int nuevoId);

    int getIdMedico() const;
    void setIdMedico(int nuevoIdMed);

    int getIdPaciente() const;
    void setIdPaciente(int nuevoIdPac);

    std::string getFecha() const;
    void setFecha(const std::string& nuevaFecha);

    std::string getHora() const;
    void setHora(const std::string& nuevaHora);

    std::string getMotivo() const;
    void setMotivo(const std::string& nuevoMotivo);

    std::string getEstado() const;
    void setEstado(const std::string& nuevoEstado);

    // Arma un texto AAAAMMDD_HHMM para poder comparar fechas facil y ordenarlas
    std::string getClaveCronologica() const;

    // Sobrecarga de operadores
    // == sirve para ver si dos turnos son el mismo o se pisan en el horario
    bool operator==(const Turno& otro) const;

    // < sirve para ordenar los turnos por fecha y hora dentro del arbol
    bool operator<(const Turno& otro) const;

    // << sirve para imprimir el turno directo con cout
    friend std::ostream& operator<<(std::ostream& os, const Turno& t);

    // Funcion amiga: puede leer los datos privados de Turno, Medico y Paciente para mostrar el comprobante
    friend void generarComprobanteTurno(const Turno& t, const Medico& m, const Paciente& p);

    // Para guardar y leer el turno desde el archivo txt
    std::string toLineaArchivo() const;
    static Turno fromLineaArchivo(const std::string& linea);
};

#endif // TURNO_H

