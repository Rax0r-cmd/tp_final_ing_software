#ifndef INTERFAZ_UI_H
#define INTERFAZ_UI_H

#include "ClinicaServicio.h"
#include "Usuario.h"
#include <string>

// Clase que dibuja todos los menus, tablas y pantallas de la consola
class InterfazUI {
private:
    ClinicaServicio servicio;
    Usuario usuarioActual;
    bool sesionActiva;

    // Login y menu de cuentas
    bool vistaLogin();
    void menuSeguridad();
    void vistaCambiarContrasena();
    void vistaListarUsuarios();
    void vistaAltaUsuario();
    void vistaCambiarEstadoUsuario();

    // Menus de cada seccion
    void menuMedicos();
    void menuPacientes();
    void menuTurnos();
    void menuReportes();

    // Pantallas de medicos
    void vistaAltaMedico();
    void vistaModificarMedico();
    void vistaBajaMedico();
    void vistaReactivarMedico();
    void vistaListarMedicos();
    void vistaBuscarMedico();

    // Pantallas de pacientes
    void vistaAltaPaciente();
    void vistaModificarPaciente();
    void vistaBajaPaciente();
    void vistaReactivarPaciente();
    void vistaListarPacientes();
    void vistaBuscarPaciente();

    // Pantallas de turnos
    void vistaAsignarTurno();
    void vistaCancelarTurno();
    void vistaReprogramarTurno();
    void vistaCambiarEstadoTurno();
    void vistaListarTurnos();
    void vistaBuscarTurno();
    void vistaImprimirComprobante();
    void vistaVisualizarArbol(); // Muestra el dibujo del arbol en pantalla

    // Pantallas de reportes
    void vistaReportePorFecha();
    void vistaReportePorMedico();
    void vistaReportePorPaciente();
    void vistaEstadisticas();

    // Partes visuales que se repiten en varias pantallas
    void imprimirBanner(const std::string& titulo);
    void imprimirPanelIndicadores();
    void imprimirBarraAtajos(const std::string& texto = "Navegacion: [0] o [ESC] Volver atras / Cancelar  •  [Enter] Confirmar");
    void imprimirMensajeExito(const std::string& msg);
    void imprimirMensajeError(const std::string& msg);
    void imprimirMensajeAviso(const std::string& msg);
    void imprimirBarraProgreso(const std::string& etiqueta, int valor, int total, const std::string& color);

    // Tablas con bordes para listar medicos, pacientes, turnos y usuarios
    void mostrarTablaMedicos(const std::string& titulo = "STAFF MEDICO REGISTRADO", bool soloActivos = false);
    void mostrarTablaMedicosFiltrada(const std::string& especialidad = "");
    void mostrarTablaPacientes(const std::string& titulo = "PADRON DE PACIENTES", bool soloActivos = false);
    void mostrarTablaTurnos(const std::string& titulo = "AGENDA CRONOLOGICA DE TURNOS");
    void mostrarTablaUsuarios();

public:
    InterfazUI();
    void ejecutar();
};

#endif // INTERFAZ_UI_H
