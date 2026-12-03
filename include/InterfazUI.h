#ifndef INTERFAZ_UI_H
#define INTERFAZ_UI_H

#include "ClinicaServicio.h"
#include "Usuario.h"
#include <string>

// Clase encargada de la vista e interaccion por consola con diseno clinico moderno,
// tablas Unicode alineadas por ancho visual UTF-8, panel de indicadores y control de acceso.
class InterfazUI {
private:
    ClinicaServicio servicio;
    Usuario usuarioActual;
    bool sesionActiva;

    // Pantalla de autenticacion y gestion de sesion
    bool vistaLogin();
    void menuSeguridad();
    void vistaCambiarContrasena();
    void vistaListarUsuarios();
    void vistaAltaUsuario();
    void vistaCambiarEstadoUsuario();

    // Submenus principales
    void menuMedicos();
    void menuPacientes();
    void menuTurnos();
    void menuReportes();

    // Vistas Medicos
    void vistaAltaMedico();
    void vistaModificarMedico();
    void vistaBajaMedico();
    void vistaReactivarMedico();
    void vistaListarMedicos();
    void vistaBuscarMedico();

    // Vistas Pacientes
    void vistaAltaPaciente();
    void vistaModificarPaciente();
    void vistaBajaPaciente();
    void vistaReactivarPaciente();
    void vistaListarPacientes();
    void vistaBuscarPaciente();

    // Vistas Turnos
    void vistaAsignarTurno();
    void vistaCancelarTurno();
    void vistaReprogramarTurno();
    void vistaCambiarEstadoTurno();
    void vistaListarTurnos();
    void vistaBuscarTurno();
    void vistaImprimirComprobante();
    void vistaVisualizarArbol(); // Visualizacion jerarquica del Arbol ABB (Recursion grafica)

    // Vistas Reportes
    void vistaReportePorFecha();
    void vistaReportePorMedico();
    void vistaReportePorPaciente();
    void vistaEstadisticas();

    // Componentes visuales reutilizables
    void imprimirBanner(const std::string& titulo);
    void imprimirPanelIndicadores();
    void imprimirBarraAtajos(const std::string& texto = "Navegacion: [0] o [ESC] Volver atras / Cancelar  •  [Enter] Confirmar");
    void imprimirMensajeExito(const std::string& msg);
    void imprimirMensajeError(const std::string& msg);
    void imprimirMensajeAviso(const std::string& msg);
    void imprimirBarraProgreso(const std::string& etiqueta, int valor, int total, const std::string& color);

    // Tablas e historiales con bordes Unicode y alineacion exacta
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
