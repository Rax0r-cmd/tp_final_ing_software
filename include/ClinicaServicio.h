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

// Clase de servicio que encapsula la logica de negocio, autenticacion, persistencia y colecciones
class ClinicaServicio {
private:
    std::vector<Medico> medicos;
    std::vector<Paciente> pacientes;
    std::vector<Turno> turnos;
    std::vector<Usuario> usuarios;

    // Estructura de datos propia en template para indexar y ordenar turnos cronologicamente
    ArbolABB<Turno> arbolTurnos;

    // Rutas fijas a los archivos en la carpeta data
    const std::string rutaMedicos   = "data/medicos.txt";
    const std::string rutaPacientes = "data/pacientes.txt";
    const std::string rutaTurnos    = "data/turnos.txt";
    const std::string rutaUsuarios  = "data/usuarios.txt";
    const std::string rutaArbol     = "data/arbol_turnos.dat"; // Persistencia de la estructura de datos

    // Generadores de IDs correlativos
    int obtenerSiguienteIdMedico() const;
    int obtenerSiguienteIdPaciente() const;
    int obtenerSiguienteIdTurno() const;
    int obtenerSiguienteIdUsuario() const;

    // Reconstruye el arbol binario a partir del vector de turnos en memoria
    void sincronizarArbol();

    // Crea cuentas por defecto si data/usuarios.txt no existe o esta vacio
    void inicializarUsuariosPorDefecto();

public:
    ClinicaServicio();
    ~ClinicaServicio();

    // Carga inicial y guardado en archivos (incluye persistencia de la estructura de datos)
    void cargarDatos();
    void guardarDatos();

    // ================= AUTENTICACION Y USUARIOS =================
    Usuario autenticarUsuario(const std::string& username, const std::string& clavePlana) const;
    void cambiarContrasena(const std::string& username, const std::string& claveActual, const std::string& claveNueva);
    void agregarUsuario(const std::string& username, const std::string& clavePlana,
                        const std::string& nombreCompleto, const std::string& rol);
    void cambiarEstadoUsuario(int idUsuario, bool nuevoEstado, const std::string& usernameActual);
    Usuario* buscarUsuarioPorUsername(const std::string& username);
    Usuario* buscarUsuarioPorId(int id);
    const std::vector<Usuario>& getUsuarios() const;

    // ================= CRUD MEDICOS =================
    void agregarMedico(const std::string& dni, const std::string& nombre,
                       const std::string& apellido, const std::string& telefono,
                       const std::string& matricula, const std::string& especialidad);
    void modificarMedico(int id, const std::string& telefono,
                         const std::string& matricula, const std::string& especialidad);
    void bajaLogicaMedico(int id);
    void reactivarMedico(int id);
    Medico* buscarMedicoPorId(int id);
    Medico* buscarMedicoPorDni(const std::string& dni);
    Medico* buscarMedicoPorMatricula(const std::string& matricula);
    const std::vector<Medico>& getMedicos() const;

    // ================= CRUD PACIENTES =================
    void agregarPaciente(const std::string& dni, const std::string& nombre,
                         const std::string& apellido, const std::string& telefono,
                         const std::string& obraSocial, const std::string& numeroAfiliado);
    void modificarPaciente(int id, const std::string& telefono,
                           const std::string& obraSocial, const std::string& numeroAfiliado);
    void bajaLogicaPaciente(int id);
    void reactivarPaciente(int id);
    Paciente* buscarPacientePorId(int id);
    Paciente* buscarPacientePorDni(const std::string& dni);
    const std::vector<Paciente>& getPacientes() const;

    // ================= GESTION DE TURNOS =================
    int asignarTurno(int idMedico, int idPaciente, const std::string& fecha,
                     const std::string& hora, const std::string& motivo);
    void cancelarTurno(int idTurno);
    void reprogramarTurno(int idTurno, const std::string& nuevaFecha, const std::string& nuevaHora);
    void cambiarEstadoTurno(int idTurno, const std::string& nuevoEstado);
    Turno* buscarTurnoPorId(int idTurno);

    // Verificacion de disponibilidad de horarios en tiempo real
    bool estaMedicoOcupado(int idMedico, const std::string& fecha, const std::string& hora, int excluirIdTurno = 0) const;
    bool estaPacienteOcupado(int idPaciente, const std::string& fecha, const std::string& hora, int excluirIdTurno = 0) const;

    // Consulta y filtrado de especialidades medicas disponibles
    std::vector<std::string> obtenerEspecialidadesDisponibles() const;
    std::vector<Medico> obtenerMedicosPorEspecialidad(const std::string& especialidad) const;

    // Listado cronologico usando el ArbolABB implementado (Recorrido inorden recursivo)
    std::vector<Turno> obtenerTurnosCronologicos() const;

    // Visualizacion del arbol (Recursion aplicada y visible)
    void mostrarEstructuraArbol() const;
    int getAlturaArbol() const;

    // Comprobante usando la funcion friend
    void imprimirTicket(int idTurno);

    // ================= REPORTES Y ESTADISTICAS =================
    std::vector<Turno> filtrarTurnosPorFecha(const std::string& fecha) const;
    std::vector<Turno> filtrarTurnosPorMedico(int idMedico) const;
    std::vector<Turno> filtrarTurnosPorPaciente(int idPaciente) const;

    // Estadisticas de uso de la clinica
    void obtenerEstadisticas(int& totalTurnos, int& pendientes, int& atendidos, int& cancelados) const;
    std::vector<std::pair<std::string, int>> obtenerTurnosPorEspecialidad() const;

    // Exportar cualquier reporte a un archivo de texto en disco
    void exportarReporteTexto(const std::string& nombreArchivo, const std::string& contenido) const;
};

#endif // CLINICA_SERVICIO_H
