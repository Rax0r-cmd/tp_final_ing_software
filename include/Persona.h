#ifndef PERSONA_H
#define PERSONA_H

#include <string>
#include <iostream>

// =========================================================================
// PUNTO 1 - POO: Clase base abstracta, encapsulamiento, static y polimorfismo
// =========================================================================
// Clase base abstracta para no repetir los datos que comparten medicos y pacientes
class Persona {
protected:
    int id;
    std::string dni;
    std::string nombre;
    std::string apellido;
    int edad;
    std::string telefono;
    bool activo; // true si esta activo, false si se le dio de baja

    // Variable static para contar cuantas personas hay creadas en memoria
    static int totalPersonas;

public:
    Persona();
    Persona(int id, const std::string& dni, const std::string& nombre,
            const std::string& apellido, int edad, const std::string& telefono, bool activo = true);
    Persona(const Persona& otra);
    Persona& operator=(const Persona& otra);
    virtual ~Persona();

    // Metodo virtual puro: hace que Persona sea abstracta
    // Asi obligamos a que Medico y Paciente armen su propia forma de mostrarse
    virtual void mostrarDatos() const = 0;

    // Getters y setters basicos
    int getId() const;
    void setId(int nuevoId);

    std::string getDni() const;
    void setDni(const std::string& nuevoDni);

    std::string getNombre() const;
    void setNombre(const std::string& nuevoNombre);

    std::string getApellido() const;
    void setApellido(const std::string& nuevoApellido);

    int getEdad() const;
    void setEdad(int nuevaEdad);

    std::string getTelefono() const;
    void setTelefono(const std::string& nuevoTel);

    bool isActivo() const;
    void setActivo(bool estado);

    // Devuelve el contador estatico de personas
    static int getTotalPersonas();
};

#endif // PERSONA_H
