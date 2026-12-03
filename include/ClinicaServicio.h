#ifndef CLINICA_SERVICIO_H
#define CLINICA_SERVICIO_H

#include <vector>
#include <string>
#include <utility>
#include "Medico.h"
#include "Paciente.h"
#include "Turno.h"
#include "Usuario.h"
#include "ArbolABB.h"

// Clase principal que maneja todas las listas, reglas de la clinica, login y guardado en archivos
class ClinicaServicio {
private:
    std::vector<Medico> medicos;
    std::vector<Paciente> pacientes;
    std::vector<Turno> turnos;
    std::vector<Usuario> usuarios;

    // Arbol binario hecho por nosotros para tener los turnos ordenados por fecha y hora
    ArbolABB<Turno> arbolTurnos;

    // Donde se guardan los archivos
    const std::string rutaMedicos   = "data/medicos.txt";
    const std::string rutaPacientes = "data/pacientes.txt";
    const std::string rutaTurnos    = "data/turnos.txt";
    const std::string rutaUsuarios  = "data/usuarios.txt";
    const std::string rutaArbol     = "data/arbol_turnos.dat";

    // Calculan el siguiente numero de ID disponible
    int obtenerSiguienteIdMedico() const;
    int obtenerSiguienteIdPaciente() const;
    int obtenerSiguienteIdTurno() const;
    int obtenerSiguienteIdUsuario() const;

    // Vuelve a cargar el arbol cuando cambia algun turno
    void sincronizarArbol();

    // Si todavia no existe el archivo de usuarios, crea admin y recepcion solos
    void inicializarUsuariosPorDefecto();

public:
    ClinicaServicio();
    ~ClinicaServicio();

    // Carga y guarda todo en los archivos
    void cargarDatos();
    void guardarDatos();

    // Parte de usuarios y login
    Usuario autenticarUsuario(const std::string& username, const std::string& clavePlana) const;
    void cambiarContrasena(const std::string& username, const std::string& claveActual, const std::string& claveNueva);
    void agregarUsuario(const std::string& username, const std::string& clavePlana,
                        const std::string& nombreCompleto, const std::string& rol);
    void cambiarEstadoUsuario(int idUsuario, bool nuevoEstado, const std::string& usernameActual);
    Usuario* buscarUsuarioPorUsername(const std::string& username);
    Usuario* buscarUsuarioPorId(int id);
    const std::vector<Usuario>& getUsuarios() const;

    // ABM y consultas de medicos
    void agregarMedico(const std::string& dni, const std::string& nombre,
                       const std::string& apellido, int edad, const std::string& telefono,
                       const std::string& matricula, const std::string& especialidad);
    void modificarMedico(int id, int edad, const std::string& telefono,
                         const std::string& matricula, const std::string& especialidad);
    void bajaLogicaMedico(int id);
    void reactivarMedico(int id);
    Medico* buscarMedicoPorId(int id);
    Medico* buscarMedicoPorDni(const std::string& dni);
    Medico* buscarMedicoPorMatricula(const std::string& matricula);
    const std::vector<Medico>& getMedicos() const;

    // ABM y consultas de pacientes
    void agregarPaciente(const std::string& dni, const std::string& nombre,
                         const std::string& apellido, int edad, const std::string& telefono,
                         const std::string& obraSocial, const std::string& numeroAfiliado);
    void modificarPaciente(int id, int edad, const std::string& telefono,
                           const std::string& obraSocial, const std::string& numeroAfiliado);
    void bajaLogicaPaciente(int id);
    void reactivarPaciente(int id);
    Paciente* buscarPacientePorId(int id);
    Paciente* buscarPacientePorDni(const std::string& dni);
    const std::vector<Paciente>& getPacientes() const;

    // Todo lo de turnos
    int asignarTurno(int idMedico, int idPaciente, const std::string& fecha,
                     const std::string& hora, const std::string& motivo);
    void cancelarTurno(int idTurno);
    void reprogramarTurno(int idTurno, const std::string& nuevaFecha, const std::string& nuevaHora);
    void cambiarEstadoTurno(int idTurno, const std::string& nuevoEstado);
    Turno* buscarTurnoPorId(int idTurno);

    // Chequean al momento si el medico o el paciente ya tienen ocupado ese horario
    bool estaMedicoOcupado(int idMedico, const std::string& fecha, const std::string& hora, int excluirIdTurno = 0) const;
    bool estaPacienteOcupado(int idPaciente, const std::string& fecha, const std::string& hora, int excluirIdTurno = 0) const;

    // Chequean coherencia de edad segun especialidad y si tienen turnos pendientes antes de dar de baja
    bool esEdadCompatibleConEspecialidad(int edad, const std::string& especialidad, std::string& mensajeError) const;
    int contarTurnosPendientesMedico(int idMedico) const;
    int contarTurnosPendientesPaciente(int idPaciente) const;

    // Devuelven las especialidades activas y los medicos de cada una
    std::vector<std::string> obtenerEspecialidadesDisponibles() const;
    std::vector<Medico> obtenerMedicosPorEspecialidad(const std::string& especialidad) const;

    // Saca los turnos ordenados recorriendo el arbol en orden
    std::vector<Turno> obtenerTurnosCronologicos() const;

    // Dibuja el arbol y devuelve cuantos niveles tiene
    void mostrarEstructuraArbol() const;
    int getAlturaArbol() const;

    // Llama a la funcion friend para mostrar el ticket del turno
    void imprimirTicket(int idTurno);

    // Filtros y estadisticas para reportes
    std::vector<Turno> filtrarTurnosPorFecha(const std::string& fecha) const;
    std::vector<Turno> filtrarTurnosPorMedico(int idMedico) const;
    std::vector<Turno> filtrarTurnosPorPaciente(int idPaciente) const;

    // Cuenta cuantos turnos hay por estado y por especialidad
    void obtenerEstadisticas(int& totalTurnos, int& pendientes, int& atendidos, int& cancelados) const;
    std::vector<std::pair<std::string, int>> obtenerTurnosPorEspecialidad() const;

    // Guarda un reporte en un archivo txt dentro de data/
    void exportarReporteTexto(const std::string& nombreArchivo, const std::string& contenido) const;
};

#endif // CLINICA_SERVICIO_H
