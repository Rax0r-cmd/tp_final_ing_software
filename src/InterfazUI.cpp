#include "../include/InterfazUI.h"
#include "../include/Validaciones.h"
#include "../include/Excepciones.h"
#include "../include/Colores.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <vector>

using namespace Validaciones;
using namespace Colores;

static const size_t ANCHO_PANEL = 92;

static void imprimirLineaCaja(const std::string& contenido, const std::string& colorBorde = TURQUESA) {
    std::cout << "  " << colorBorde << "│ " << RESET
              << padDerecha(contenido, ANCHO_PANEL - 2)
              << colorBorde << " │" << RESET << "\n";
}

static void imprimirOpcionMenu(const std::string& tecla, const std::string& titulo,
                               const std::string& descripcion, const std::string& colorTecla = AMARILLO) {
    std::string linea = " " + colorTecla + NEGRITA + "[" + tecla + "]" + RESET + "  "
                      + BLANCO + padDerecha(titulo, 30) + RESET + " "
                      + GRIS + descripcion + RESET;
    imprimirLineaCaja(linea);
}

InterfazUI::InterfazUI() : sesionActiva(false) {
    activarColoresWindows();
}

// Dibujos y mensajes que usamos en varias pantallas

void InterfazUI::imprimirBanner(const std::string& titulo) {
    limpiarPantalla();

    std::string rolCorto = (usuarioActual.getRol() == "ADMINISTRADOR") ? "ADMIN" : usuarioActual.getRol();
    std::string operadorInfo = sesionActiva
        ? (usuarioActual.getNombreCompleto() + " [" + rolCorto + "]")
        : "Sin sesion iniciada";

    std::string fechaHora = "Fecha: " + obtenerFechaActualStr() + "  •  Hora: " + obtenerHoraActualStr() + " hs";

    std::cout << "\n";
    std::cout << "  " << CIAN << "╔" << repetir("═", ANCHO_PANEL) << "╗" << RESET << "\n";
    std::cout << "  " << CIAN << "║" << RESET << BG_HEADER
              << padDerecha("  ✚  MEDSYS CLINICA CENTRAL", 46)
              << "│"
              << padDerecha("  SISTEMA INTEGRAL DE TURNOS MEDICOS v2.0", 45)
              << RESET << CIAN << "║" << RESET << "\n";
    std::cout << "  " << CIAN << "╠" << repetir("═", ANCHO_PANEL) << "╣" << RESET << "\n";

    std::string colIzq1 = "  " + AMARILLO + "▸ " + RESET + BLANCO + titulo + RESET;
    std::string colDer1 = "  " + GRIS + "Operador: " + RESET + VERDE + operadorInfo + RESET;
    std::cout << "  " << CIAN << "║" << RESET
              << padDerecha(colIzq1, 46)
              << GRIS_SUAVE << "│" << RESET
              << padDerecha(colDer1, 45)
              << CIAN << "║" << RESET << "\n";

    std::string colIzq2 = "  " + GRIS + fechaHora + RESET;
    std::string colDer2 = "  " + GRIS + "Proteccion: " + RESET + AZUL + "Validacion estricta activa" + RESET;
    std::cout << "  " << CIAN << "║" << RESET
              << padDerecha(colIzq2, 46)
              << GRIS_SUAVE << "│" << RESET
              << padDerecha(colDer2, 45)
              << CIAN << "║" << RESET << "\n";

    std::cout << "  " << CIAN << "╚" << repetir("═", ANCHO_PANEL) << "╝" << RESET << "\n\n";
}

void InterfazUI::imprimirPanelIndicadores() {
    int totalTurnos = 0, pendientes = 0, atendidos = 0, cancelados = 0;
    servicio.obtenerEstadisticas(totalTurnos, pendientes, atendidos, cancelados);

    int medActivos = 0;
    for (const auto& m : servicio.getMedicos()) if (m.isActivo()) medActivos++;
    int pacActivos = 0;
    for (const auto& p : servicio.getPacientes()) if (p.isActivo()) pacActivos++;

    const size_t CW = 20; // ancho de cada tarjetita para que coincida con el cuadro de abajo
    std::string sep = "  ";

    std::cout << "  "
              << AZUL << "┌" << repetir("─", CW) << "┐" << RESET << sep
              << CIAN << "┌" << repetir("─", CW) << "┐" << RESET << sep
              << AMARILLO << "┌" << repetir("─", CW) << "┐" << RESET << sep
              << VERDE << "┌" << repetir("─", CW) << "┐" << RESET << "\n";

    std::cout << "  "
              << AZUL << "│" << RESET << GRIS << padCentrar("MEDICOS ACTIVOS", CW) << RESET << AZUL << "│" << RESET << sep
              << CIAN << "│" << RESET << GRIS << padCentrar("PACIENTES ACTIVOS", CW) << RESET << CIAN << "│" << RESET << sep
              << AMARILLO << "│" << RESET << GRIS << padCentrar("TURNOS PENDIENTES", CW) << RESET << AMARILLO << "│" << RESET << sep
              << VERDE << "│" << RESET << GRIS << padCentrar("CONSULTAS ATENDIDAS", CW) << RESET << VERDE << "│" << RESET << "\n";

    std::cout << "  "
              << AZUL << "│" << RESET << BLANCO << padCentrar(std::to_string(medActivos) + " / " + std::to_string(servicio.getMedicos().size()), CW) << RESET << AZUL << "│" << RESET << sep
              << CIAN << "│" << RESET << BLANCO << padCentrar(std::to_string(pacActivos) + " / " + std::to_string(servicio.getPacientes().size()), CW) << RESET << CIAN << "│" << RESET << sep
              << AMARILLO << "│" << RESET << AMARILLO << NEGRITA << padCentrar(std::to_string(pendientes), CW) << RESET << AMARILLO << "│" << RESET << sep
              << VERDE << "│" << RESET << VERDE << NEGRITA << padCentrar(std::to_string(atendidos), CW) << RESET << VERDE << "│" << RESET << "\n";

    std::cout << "  "
              << AZUL << "└" << repetir("─", CW) << "┘" << RESET << sep
              << CIAN << "└" << repetir("─", CW) << "┘" << RESET << sep
              << AMARILLO << "└" << repetir("─", CW) << "┘" << RESET << sep
              << VERDE << "└" << repetir("─", CW) << "┘" << RESET << "\n\n";
}

void InterfazUI::imprimirBarraAtajos(const std::string& texto) {
    std::cout << "  " << GRIS_SUAVE << "┌" << repetir("─", ANCHO_PANEL) << "┐" << RESET << "\n";
    std::cout << "  " << GRIS_SUAVE << "│ " << RESET << GRIS
              << padDerecha("i  " + texto, ANCHO_PANEL - 2)
              << RESET << GRIS_SUAVE << " │" << RESET << "\n";
    std::cout << "  " << GRIS_SUAVE << "└" << repetir("─", ANCHO_PANEL) << "┘" << RESET << "\n\n";
}

void InterfazUI::imprimirMensajeExito(const std::string& msg) {
    std::cout << "\n  " << VERDE << "┌" << repetir("─", ANCHO_PANEL) << "┐" << RESET << "\n";
    std::cout << "  " << VERDE << "│ " << NEGRITA << padDerecha("[✓] " + msg, ANCHO_PANEL - 2) << RESET << VERDE << " │" << RESET << "\n";
    std::cout << "  " << VERDE << "└" << repetir("─", ANCHO_PANEL) << "┘" << RESET << "\n";
}

void InterfazUI::imprimirMensajeError(const std::string& msg) {
    std::cout << "\n  " << ROJO << "┌" << repetir("─", ANCHO_PANEL) << "┐" << RESET << "\n";
    std::cout << "  " << ROJO << "│ " << NEGRITA << padDerecha("[✕] " + msg, ANCHO_PANEL - 2) << RESET << ROJO << " │" << RESET << "\n";
    std::cout << "  " << ROJO << "└" << repetir("─", ANCHO_PANEL) << "┘" << RESET << "\n";
}

void InterfazUI::imprimirMensajeAviso(const std::string& msg) {
    std::cout << "\n  " << AMARILLO << "┌" << repetir("─", ANCHO_PANEL) << "┐" << RESET << "\n";
    std::cout << "  " << AMARILLO << "│ " << NEGRITA << padDerecha("[!] " + msg, ANCHO_PANEL - 2) << RESET << AMARILLO << " │" << RESET << "\n";
    std::cout << "  " << AMARILLO << "└" << repetir("─", ANCHO_PANEL) << "┘" << RESET << "\n";
}

void InterfazUI::imprimirBarraProgreso(const std::string& etiqueta, int valor, int total, const std::string& color) {
    const int anchoBarra = 26;
    double porcentaje = (total > 0) ? (valor * 100.0 / total) : 0.0;
    int llenos = (total > 0) ? static_cast<int>((valor * anchoBarra) / total) : 0;
    if (llenos > anchoBarra) llenos = anchoBarra;

    std::ostringstream pctStr;
    pctStr << std::fixed << std::setprecision(1) << std::setw(5) << porcentaje << "%";

    std::string barra = color + repetir("█", static_cast<size_t>(llenos))
                      + GRIS_SUAVE + repetir("░", static_cast<size_t>(anchoBarra - llenos)) + RESET;

    std::cout << "    " << BLANCO << padDerecha(etiqueta, 24) << RESET
              << " " << barra << "  "
              << color << NEGRITA << pctStr.str() << RESET
              << GRIS << "  (" << valor << " turnos)" << RESET << "\n";
}

// Pantalla de login (pide usuario y contrasena)

bool InterfazUI::vistaLogin() {
    const int MAX_INTENTOS = 3;
    int intentos = 0;

    while (intentos < MAX_INTENTOS) {
        limpiarPantalla();
        const size_t W = 76;

        std::cout << "\n\n";
        std::cout << "        " << CIAN << "╔" << repetir("═", W) << "╗" << RESET << "\n";
        std::cout << "        " << CIAN << "║" << RESET << BG_HEADER << padCentrar(" ", W) << RESET << CIAN << "║" << RESET << "\n";
        std::cout << "        " << CIAN << "║" << RESET << BG_HEADER
                  << padCentrar("✚   MEDSYS PRO  •  CLINICA CENTRAL   ✚", W)
                  << RESET << CIAN << "║" << RESET << "\n";
        std::cout << "        " << CIAN << "║" << RESET << BG_HEADER
                  << padCentrar("Sistema Integral de Gestion de Medicos, Pacientes y Turnos", W)
                  << RESET << CIAN << "║" << RESET << "\n";
        std::cout << "        " << CIAN << "║" << RESET << BG_HEADER << padCentrar(" ", W) << RESET << CIAN << "║" << RESET << "\n";
        std::cout << "        " << CIAN << "╠" << repetir("═", W) << "╣" << RESET << "\n";
        std::cout << "        " << CIAN << "║" << RESET << AMARILLO << NEGRITA
                  << padCentrar("CONTROL DE ACCESO DE OPERADORES", W)
                  << RESET << CIAN << "║" << RESET << "\n";
        std::cout << "        " << CIAN << "╟" << repetir("─", W) << "╢" << RESET << "\n";
        std::cout << "        " << CIAN << "║ " << RESET << GRIS
                  << padDerecha("Ingrese sus credenciales autorizadas para operar la agenda clinica.", W - 2)
                  << RESET << CIAN << " ║" << RESET << "\n";
        std::cout << "        " << CIAN << "║ " << RESET << GRIS
                  << padDerecha("Intento actual: " + std::to_string(intentos + 1) + " de " + std::to_string(MAX_INTENTOS) +
                                "   •   Presione [0] o [ESC] para salir del sistema.", W - 2)
                  << RESET << CIAN << " ║" << RESET << "\n";
        std::cout << "        " << CIAN << "╚" << repetir("═", W) << "╝" << RESET << "\n\n";

        std::string user = leerUsuario("        " + CIAN + "▸ " + BLANCO + "Usuario      : " + RESET, true);
        if (user == "0") {
            std::cout << "\n        " << GRIS << "Cerrando sistema de forma segura. Hasta pronto.\n" << RESET;
            return false;
        }

        std::string pass = leerContrasena("        " + CIAN + "▸ " + BLANCO + "Contrasena   : " + RESET, true);
        if (pass == "0") {
            std::cout << "\n        " << GRIS << "Acceso cancelado. Saliendo del sistema.\n" << RESET;
            return false;
        }

        try {
            usuarioActual = servicio.autenticarUsuario(user, pass);
            sesionActiva = true;
            std::cout << "\n        " << VERDE << "┌" << repetir("─", W) << "┐" << RESET << "\n";
            std::cout << "        " << VERDE << "│ " << NEGRITA
                      << padDerecha("[✓] Bienvenido/a, " + usuarioActual.getNombreCompleto() +
                                    "  (Perfil: " + usuarioActual.getRol() + ")", W - 2)
                      << RESET << VERDE << " │" << RESET << "\n";
            std::cout << "        " << VERDE << "└" << repetir("─", W) << "┘" << RESET << "\n";
            return true;
        } catch (const AutenticacionException& e) {
            intentos++;
            std::cout << "\n        " << ROJO << "┌" << repetir("─", W) << "┐" << RESET << "\n";
            std::cout << "        " << ROJO << "│ " << NEGRITA
                      << padDerecha("[✕] " + std::string(e.what()), W - 2)
                      << RESET << ROJO << " │" << RESET << "\n";
            if (intentos < MAX_INTENTOS) {
                std::cout << "        " << ROJO << "│ " << RESET << AMARILLO
                          << padDerecha("Le quedan " + std::to_string(MAX_INTENTOS - intentos) + " intento(s) antes del bloqueo de seguridad.", W - 2)
                          << RESET << ROJO << " │" << RESET << "\n";
            } else {
                std::cout << "        " << ROJO << "│ " << RESET << ROJO
                          << padDerecha("Limite de intentos excedido. El programa se cerrara por seguridad.", W - 2)
                          << RESET << ROJO << " │" << RESET << "\n";
            }
            std::cout << "        " << ROJO << "└" << repetir("─", W) << "┘" << RESET << "\n";
            pausar();
        }
    }

    return false;
}

// Tablas para mostrar medicos, pacientes, turnos y usuarios

void InterfazUI::mostrarTablaMedicos(const std::string& titulo, bool soloActivos) {
    const auto& lista = servicio.getMedicos();

    int visibles = 0;
    for (const auto& m : lista) {
        if (!soloActivos || m.isActivo()) visibles++;
    }

    // Anchos de cada columna de la tabla de medicos (la columna de nombres se agranda sola si hay 2 nombres/apellidos)
    size_t cNom = 26;
    for (const auto& m : lista) {
        if (soloActivos && !m.isActivo()) continue;
        size_t largo = longitudVisual(m.getApellido() + ", " + m.getNombre());
        if (largo > cNom) cNom = largo;
    }
    if (cNom > 38) cNom = 38;
    const size_t cId = 4, cDni = 10, cEd = 4, cMat = 10, cEsp = 15, cTel = 11, cEst = 9;
    std::string bordeSup = "┌" + repetir("─", cId + 2) + "┬" + repetir("─", cDni + 2) + "┬" + repetir("─", cNom + 2)
                         + "┬" + repetir("─", cEd + 2) + "┬" + repetir("─", cMat + 2) + "┬" + repetir("─", cEsp + 2)
                         + "┬" + repetir("─", cTel + 2) + "┬" + repetir("─", cEst + 2) + "┐";
    std::string bordeMid = "├" + repetir("─", cId + 2) + "┼" + repetir("─", cDni + 2) + "┼" + repetir("─", cNom + 2)
                         + "┼" + repetir("─", cEd + 2) + "┼" + repetir("─", cMat + 2) + "┼" + repetir("─", cEsp + 2)
                         + "┼" + repetir("─", cTel + 2) + "┼" + repetir("─", cEst + 2) + "┤";
    std::string bordeInf = "└" + repetir("─", cId + 2) + "┴" + repetir("─", cDni + 2) + "┴" + repetir("─", cNom + 2)
                         + "┴" + repetir("─", cEd + 2) + "┴" + repetir("─", cMat + 2) + "┴" + repetir("─", cEsp + 2)
                         + "┴" + repetir("─", cTel + 2) + "┴" + repetir("─", cEst + 2) + "┘";

    std::cout << "  " << AMARILLO << NEGRITA << "▸ " << titulo << RESET
              << GRIS << " (" << visibles << " registros)" << RESET << "\n";
    std::cout << "  " << TURQUESA << bordeSup << RESET << "\n";

    std::cout << "  " << TURQUESA << "│ " << RESET << BLANCO << padDerecha("ID", cId)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("DNI", cDni)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Apellido y Nombre", cNom)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Edad", cEd)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Matricula", cMat)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Especialidad", cEsp)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Telefono", cTel)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Estado", cEst)
              << TURQUESA << " │" << RESET << "\n";
    std::cout << "  " << TURQUESA << bordeMid << RESET << "\n";

    if (visibles == 0) {
        size_t innerTotal = cId + cDni + cNom + cEd + cMat + cEsp + cTel + cEst + 7 * 3;
        std::cout << "  " << TURQUESA << "│ " << RESET << GRIS
                  << padCentrar("(No hay profesionales registrados para mostrar)", innerTotal)
                  << RESET << TURQUESA << " │" << RESET << "\n";
        std::cout << "  " << TURQUESA << bordeInf << RESET << "\n";
        return;
    }

    for (const auto& m : lista) {
        if (soloActivos && !m.isActivo()) continue;
        std::string nombreCompleto = m.getApellido() + ", " + m.getNombre();
        std::string estCol = m.isActivo() ? (VERDE + "● Activo" + RESET) : (ROJO + "○ Baja" + RESET);

        std::cout << "  " << TURQUESA << "│ " << RESET << AMARILLO << padDerecha(std::to_string(m.getId()), cId) << RESET
                  << TURQUESA << " │ " << RESET << padDerecha(m.getDni(), cDni)
                  << TURQUESA << " │ " << RESET << BLANCO << padDerecha(nombreCompleto, cNom) << RESET
                  << TURQUESA << " │ " << RESET << padDerecha(std::to_string(m.getEdad()), cEd)
                  << TURQUESA << " │ " << RESET << padDerecha(m.getMatricula(), cMat)
                  << TURQUESA << " │ " << RESET << AZUL << padDerecha(m.getEspecialidad(), cEsp) << RESET
                  << TURQUESA << " │ " << RESET << padDerecha(m.getTelefono(), cTel)
                  << TURQUESA << " │ " << RESET << padDerecha(estCol, cEst)
                  << TURQUESA << " │" << RESET << "\n";
    }
    std::cout << "  " << TURQUESA << bordeInf << RESET << "\n";
}

void InterfazUI::mostrarTablaMedicosFiltrada(const std::string& especialidad) {
    auto lista = servicio.obtenerMedicosPorEspecialidad(especialidad);
    std::string titulo = especialidad.empty()
        ? "TODOS LOS MEDICOS ACTIVOS DISPONIBLES"
        : ("PROFESIONALES DISPONIBLES EN " + aMayusculasAscii(especialidad));

    size_t cNom = 26;
    for (const auto& m : lista) {
        size_t largo = longitudVisual(m.getApellido() + ", " + m.getNombre());
        if (largo > cNom) cNom = largo;
    }
    if (cNom > 38) cNom = 38;
    const size_t cId = 4, cDni = 10, cEd = 4, cMat = 10, cEsp = 15, cTel = 11, cEst = 9;
    std::string bordeSup = "┌" + repetir("─", cId + 2) + "┬" + repetir("─", cDni + 2) + "┬" + repetir("─", cNom + 2)
                         + "┬" + repetir("─", cEd + 2) + "┬" + repetir("─", cMat + 2) + "┬" + repetir("─", cEsp + 2)
                         + "┬" + repetir("─", cTel + 2) + "┬" + repetir("─", cEst + 2) + "┐";
    std::string bordeMid = "├" + repetir("─", cId + 2) + "┼" + repetir("─", cDni + 2) + "┼" + repetir("─", cNom + 2)
                         + "┼" + repetir("─", cEd + 2) + "┼" + repetir("─", cMat + 2) + "┼" + repetir("─", cEsp + 2)
                         + "┼" + repetir("─", cTel + 2) + "┼" + repetir("─", cEst + 2) + "┤";
    std::string bordeInf = "└" + repetir("─", cId + 2) + "┴" + repetir("─", cDni + 2) + "┴" + repetir("─", cNom + 2)
                         + "┴" + repetir("─", cEd + 2) + "┴" + repetir("─", cMat + 2) + "┴" + repetir("─", cEsp + 2)
                         + "┴" + repetir("─", cTel + 2) + "┴" + repetir("─", cEst + 2) + "┘";

    std::cout << "  " << AMARILLO << NEGRITA << "▸ " << titulo << RESET
              << GRIS << " (" << lista.size() << " disponibles)" << RESET << "\n";
    std::cout << "  " << TURQUESA << bordeSup << RESET << "\n";

    std::cout << "  " << TURQUESA << "│ " << RESET << BLANCO << padDerecha("ID", cId)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("DNI", cDni)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Apellido y Nombre", cNom)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Edad", cEd)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Matricula", cMat)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Especialidad", cEsp)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Telefono", cTel)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Estado", cEst)
              << TURQUESA << " │" << RESET << "\n";
    std::cout << "  " << TURQUESA << bordeMid << RESET << "\n";

    if (lista.empty()) {
        size_t innerTotal = cId + cDni + cNom + cEd + cMat + cEsp + cTel + cEst + 7 * 3;
        std::cout << "  " << TURQUESA << "│ " << RESET << GRIS
                  << padCentrar("(No hay profesionales activos en esta especialidad)", innerTotal)
                  << RESET << TURQUESA << " │" << RESET << "\n";
        std::cout << "  " << TURQUESA << bordeInf << RESET << "\n";
        return;
    }

    for (const auto& m : lista) {
        std::string nombreCompleto = m.getApellido() + ", " + m.getNombre();
        std::cout << "  " << TURQUESA << "│ " << RESET << AMARILLO << padDerecha(std::to_string(m.getId()), cId) << RESET
                  << TURQUESA << " │ " << RESET << padDerecha(m.getDni(), cDni)
                  << TURQUESA << " │ " << RESET << BLANCO << padDerecha(nombreCompleto, cNom) << RESET
                  << TURQUESA << " │ " << RESET << padDerecha(std::to_string(m.getEdad()), cEd)
                  << TURQUESA << " │ " << RESET << padDerecha(m.getMatricula(), cMat)
                  << TURQUESA << " │ " << RESET << AZUL << padDerecha(m.getEspecialidad(), cEsp) << RESET
                  << TURQUESA << " │ " << RESET << padDerecha(m.getTelefono(), cTel)
                  << TURQUESA << " │ " << RESET << VERDE << padDerecha("● Activo", cEst) << RESET
                  << TURQUESA << " │" << RESET << "\n";
    }
    std::cout << "  " << TURQUESA << bordeInf << RESET << "\n";
}

void InterfazUI::mostrarTablaPacientes(const std::string& titulo, bool soloActivos) {
    const auto& lista = servicio.getPacientes();

    int visibles = 0;
    for (const auto& p : lista) {
        if (!soloActivos || p.isActivo()) visibles++;
    }

    size_t cNom = 26;
    for (const auto& p : lista) {
        if (soloActivos && !p.isActivo()) continue;
        size_t largo = longitudVisual(p.getApellido() + ", " + p.getNombre());
        if (largo > cNom) cNom = largo;
    }
    if (cNom > 38) cNom = 38;
    const size_t cId = 4, cDni = 10, cEd = 4, cOs = 13, cAf = 12, cTel = 11, cEst = 9;
    std::string bordeSup = "┌" + repetir("─", cId + 2) + "┬" + repetir("─", cDni + 2) + "┬" + repetir("─", cNom + 2)
                         + "┬" + repetir("─", cEd + 2) + "┬" + repetir("─", cOs + 2) + "┬" + repetir("─", cAf + 2)
                         + "┬" + repetir("─", cTel + 2) + "┬" + repetir("─", cEst + 2) + "┐";
    std::string bordeMid = "├" + repetir("─", cId + 2) + "┼" + repetir("─", cDni + 2) + "┼" + repetir("─", cNom + 2)
                         + "┼" + repetir("─", cEd + 2) + "┼" + repetir("─", cOs + 2) + "┼" + repetir("─", cAf + 2)
                         + "┼" + repetir("─", cTel + 2) + "┼" + repetir("─", cEst + 2) + "┤";
    std::string bordeInf = "└" + repetir("─", cId + 2) + "┴" + repetir("─", cDni + 2) + "┴" + repetir("─", cNom + 2)
                         + "┴" + repetir("─", cEd + 2) + "┴" + repetir("─", cOs + 2) + "┴" + repetir("─", cAf + 2)
                         + "┴" + repetir("─", cTel + 2) + "┴" + repetir("─", cEst + 2) + "┘";

    std::cout << "  " << AMARILLO << NEGRITA << "▸ " << titulo << RESET
              << GRIS << " (" << visibles << " registros)" << RESET << "\n";
    std::cout << "  " << TURQUESA << bordeSup << RESET << "\n";

    std::cout << "  " << TURQUESA << "│ " << RESET << BLANCO << padDerecha("ID", cId)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("DNI", cDni)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Apellido y Nombre", cNom)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Edad", cEd)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Obra Social", cOs)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Nro Afiliado", cAf)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Telefono", cTel)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Estado", cEst)
              << TURQUESA << " │" << RESET << "\n";
    std::cout << "  " << TURQUESA << bordeMid << RESET << "\n";

    if (visibles == 0) {
        size_t innerTotal = cId + cDni + cNom + cEd + cOs + cAf + cTel + cEst + 7 * 3;
        std::cout << "  " << TURQUESA << "│ " << RESET << GRIS
                  << padCentrar("(No hay pacientes registrados para mostrar)", innerTotal)
                  << RESET << TURQUESA << " │" << RESET << "\n";
        std::cout << "  " << TURQUESA << bordeInf << RESET << "\n";
        return;
    }

    for (const auto& p : lista) {
        if (soloActivos && !p.isActivo()) continue;
        std::string nombreCompleto = p.getApellido() + ", " + p.getNombre();
        std::string estCol = p.isActivo() ? (VERDE + "● Activo" + RESET) : (ROJO + "○ Baja" + RESET);

        std::cout << "  " << TURQUESA << "│ " << RESET << AMARILLO << padDerecha(std::to_string(p.getId()), cId) << RESET
                  << TURQUESA << " │ " << RESET << padDerecha(p.getDni(), cDni)
                  << TURQUESA << " │ " << RESET << BLANCO << padDerecha(nombreCompleto, cNom) << RESET
                  << TURQUESA << " │ " << RESET << padDerecha(std::to_string(p.getEdad()), cEd)
                  << TURQUESA << " │ " << RESET << AZUL << padDerecha(p.getObraSocial(), cOs) << RESET
                  << TURQUESA << " │ " << RESET << padDerecha(p.getNumeroAfiliado(), cAf)
                  << TURQUESA << " │ " << RESET << padDerecha(p.getTelefono(), cTel)
                  << TURQUESA << " │ " << RESET << padDerecha(estCol, cEst)
                  << TURQUESA << " │" << RESET << "\n";
    }
    std::cout << "  " << TURQUESA << bordeInf << RESET << "\n";
}

void InterfazUI::mostrarTablaTurnos(const std::string& titulo) {
    auto lista = servicio.obtenerTurnosCronologicos();

    size_t cMed = 17, cPac = 22;
    for (const auto& t : lista) {
        Medico* m = servicio.buscarMedicoPorId(t.getIdMedico());
        Paciente* p = servicio.buscarPacientePorId(t.getIdPaciente());
        if (m) {
            size_t lm = longitudVisual("Dr. " + m->getApellido());
            if (lm > cMed) cMed = lm;
        }
        if (p) {
            size_t lp = longitudVisual(p->getApellido() + ", " + p->getNombre());
            if (lp > cPac) cPac = lp;
        }
    }
    if (cMed > 24) cMed = 24;
    if (cPac > 30) cPac = 30;
    const size_t cId = 4, cFec = 10, cHor = 5, cEsp = 14, cEst = 11, cMot = 17;
    std::string bordeSup = "┌" + repetir("─", cId + 2) + "┬" + repetir("─", cFec + 2) + "┬" + repetir("─", cHor + 2)
                         + "┬" + repetir("─", cEsp + 2) + "┬" + repetir("─", cMed + 2) + "┬" + repetir("─", cPac + 2)
                         + "┬" + repetir("─", cEst + 2) + "┬" + repetir("─", cMot + 2) + "┐";
    std::string bordeMid = "├" + repetir("─", cId + 2) + "┼" + repetir("─", cFec + 2) + "┼" + repetir("─", cHor + 2)
                         + "┼" + repetir("─", cEsp + 2) + "┼" + repetir("─", cMed + 2) + "┼" + repetir("─", cPac + 2)
                         + "┼" + repetir("─", cEst + 2) + "┼" + repetir("─", cMot + 2) + "┤";
    std::string bordeInf = "└" + repetir("─", cId + 2) + "┴" + repetir("─", cFec + 2) + "┴" + repetir("─", cHor + 2)
                         + "┴" + repetir("─", cEsp + 2) + "┴" + repetir("─", cMed + 2) + "┴" + repetir("─", cPac + 2)
                         + "┴" + repetir("─", cEst + 2) + "┴" + repetir("─", cMot + 2) + "┘";

    std::cout << "  " << AMARILLO << NEGRITA << "▸ " << titulo << RESET
              << GRIS << " (" << lista.size() << " turnos ordenados cronologicamente)" << RESET << "\n";
    std::cout << "  " << TURQUESA << bordeSup << RESET << "\n";

    std::cout << "  " << TURQUESA << "│ " << RESET << BLANCO << padDerecha("ID", cId)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Fecha", cFec)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Hora", cHor)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Especialidad", cEsp)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Profesional", cMed)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Paciente", cPac)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Estado", cEst)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Motivo", cMot)
              << TURQUESA << " │" << RESET << "\n";
    std::cout << "  " << TURQUESA << bordeMid << RESET << "\n";

    if (lista.empty()) {
        size_t innerTotal = cId + cFec + cHor + cEsp + cMed + cPac + cEst + cMot + 7 * 3;
        std::cout << "  " << TURQUESA << "│ " << RESET << GRIS
                  << padCentrar("(No hay turnos registrados en la agenda)", innerTotal)
                  << RESET << TURQUESA << " │" << RESET << "\n";
        std::cout << "  " << TURQUESA << bordeInf << RESET << "\n";
        return;
    }

    for (const auto& t : lista) {
        Medico* m = servicio.buscarMedicoPorId(t.getIdMedico());
        Paciente* p = servicio.buscarPacientePorId(t.getIdPaciente());

        std::string esp = (m ? m->getEspecialidad() : "-");
        std::string nombreMed = (m ? "Dr. " + m->getApellido() : "ID " + std::to_string(t.getIdMedico()));
        std::string nombrePac = (p ? p->getApellido() + ", " + p->getNombre() : "ID " + std::to_string(t.getIdPaciente()));

        std::string estBadge;
        if (t.getEstado() == "PENDIENTE")      estBadge = AMARILLO + "◔ PENDIENTE" + RESET;
        else if (t.getEstado() == "ATENDIDO")  estBadge = VERDE + "✓ ATENDIDO" + RESET;
        else if (t.getEstado() == "CANCELADO") estBadge = ROJO + "✕ CANCELADO" + RESET;
        else                                   estBadge = t.getEstado();

        std::cout << "  " << TURQUESA << "│ " << RESET << AMARILLO << padDerecha(std::to_string(t.getIdTurno()), cId) << RESET
                  << TURQUESA << " │ " << RESET << padDerecha(t.getFecha(), cFec)
                  << TURQUESA << " │ " << RESET << CIAN << padDerecha(t.getHora(), cHor) << RESET
                  << TURQUESA << " │ " << RESET << AZUL << padDerecha(esp, cEsp) << RESET
                  << TURQUESA << " │ " << RESET << BLANCO << padDerecha(nombreMed, cMed) << RESET
                  << TURQUESA << " │ " << RESET << padDerecha(nombrePac, cPac)
                  << TURQUESA << " │ " << RESET << padDerecha(estBadge, cEst)
                  << TURQUESA << " │ " << RESET << GRIS << padDerecha(t.getMotivo(), cMot) << RESET
                  << TURQUESA << " │" << RESET << "\n";
    }
    std::cout << "  " << TURQUESA << bordeInf << RESET << "\n";
}

void InterfazUI::mostrarTablaUsuarios() {
    const auto& lista = servicio.getUsuarios();
    const size_t cId = 4, cUsr = 18, cNom = 28, cRol = 16, cEst = 12;

    std::string bordeSup = "┌" + repetir("─", cId + 2) + "┬" + repetir("─", cUsr + 2) + "┬" + repetir("─", cNom + 2)
                         + "┬" + repetir("─", cRol + 2) + "┬" + repetir("─", cEst + 2) + "┐";
    std::string bordeMid = "├" + repetir("─", cId + 2) + "┼" + repetir("─", cUsr + 2) + "┼" + repetir("─", cNom + 2)
                         + "┼" + repetir("─", cRol + 2) + "┼" + repetir("─", cEst + 2) + "┤";
    std::string bordeInf = "└" + repetir("─", cId + 2) + "┴" + repetir("─", cUsr + 2) + "┴" + repetir("─", cNom + 2)
                         + "┴" + repetir("─", cRol + 2) + "┴" + repetir("─", cEst + 2) + "┘";

    std::cout << "  " << AMARILLO << NEGRITA << "▸ OPERADORES AUTORIZADOS DEL SISTEMA" << RESET << "\n";
    std::cout << "  " << TURQUESA << bordeSup << RESET << "\n";
    std::cout << "  " << TURQUESA << "│ " << RESET << BLANCO << padDerecha("ID", cId)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Usuario", cUsr)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Nombre Completo", cNom)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Rol", cRol)
              << TURQUESA << " │ " << RESET << BLANCO << padDerecha("Estado", cEst)
              << TURQUESA << " │" << RESET << "\n";
    std::cout << "  " << TURQUESA << bordeMid << RESET << "\n";

    for (const auto& u : lista) {
        std::string estCol = u.isActivo() ? (VERDE + "● Activo" + RESET) : (ROJO + "○ Inactivo" + RESET);
        std::string rolCol = (u.getRol() == "ADMINISTRADOR") ? (MAGENTA + u.getRol() + RESET) : (AZUL + u.getRol() + RESET);
        std::cout << "  " << TURQUESA << "│ " << RESET << AMARILLO << padDerecha(std::to_string(u.getId()), cId) << RESET
                  << TURQUESA << " │ " << RESET << BLANCO << padDerecha(u.getUsername(), cUsr) << RESET
                  << TURQUESA << " │ " << RESET << padDerecha(u.getNombreCompleto(), cNom)
                  << TURQUESA << " │ " << RESET << padDerecha(rolCol, cRol)
                  << TURQUESA << " │ " << RESET << padDerecha(estCol, cEst)
                  << TURQUESA << " │" << RESET << "\n";
    }
    std::cout << "  " << TURQUESA << bordeInf << RESET << "\n";
}

// =========================================================================
// PUNTO 3 - MENU PRINCIPAL CON ABML / CRUD COMPLETO (+ OPCIONAL 2 INTERFAZ)
// =========================================================================
// Menu principal del programa

void InterfazUI::ejecutar() {
    bool salirApp = false;

    while (!salirApp) {
        if (!sesionActiva) {
            if (!vistaLogin()) {
                return;
            }
        }

        int opcion = -1;
        do {
            imprimirBanner("PANEL PRINCIPAL");
            imprimirPanelIndicadores();

            std::cout << "  " << TURQUESA << "┌" << repetir("─", ANCHO_PANEL) << "┐" << RESET << "\n";
            imprimirLineaCaja(CIAN + NEGRITA + "MODULOS DEL SISTEMA" + RESET);
            std::cout << "  " << TURQUESA << "├" << repetir("─", ANCHO_PANEL) << "┤" << RESET << "\n";
            imprimirOpcionMenu("1", "Staff Medico", "Altas, modificaciones, bajas logicas y especialidades");
            imprimirOpcionMenu("2", "Padron de Pacientes", "Registro, obras sociales, afiliados y busquedas");
            imprimirOpcionMenu("3", "Agenda y Turnos", "Reserva por especialidad, tickets y arbol cronologico");
            imprimirOpcionMenu("4", "Reportes y Estadisticas", "Listados por fecha/medico/paciente y exportacion");
            imprimirOpcionMenu("5", "Seguridad y Sesion", "Cambiar contrasena, operadores y cerrar sesion", MAGENTA);
            std::cout << "  " << TURQUESA << "├" << repetir("─", ANCHO_PANEL) << "┤" << RESET << "\n";
            imprimirOpcionMenu("0", "Guardar y Salir", "Resguardar toda la informacion y cerrar el programa", ROJO);
            std::cout << "  " << TURQUESA << "└" << repetir("─", ANCHO_PANEL) << "┘" << RESET << "\n\n";

            imprimirBarraAtajos("Ingrese el numero del modulo [0-5]  •  [ESC] Guardar y salir");
            opcion = leerEntero("  " + CIAN + "▸ " + BLANCO + "Seleccione una opcion [0-5]: " + RESET, 0, 5);

            switch (opcion) {
                case 1: menuMedicos(); break;
                case 2: menuPacientes(); break;
                case 3: menuTurnos(); break;
                case 4: menuReportes(); break;
                case 5:
                    menuSeguridad();
                    if (!sesionActiva) {
                        opcion = -2; // Salimos del menu para volver a pedir usuario y clave
                    }
                    break;
                case 0:
                    servicio.guardarDatos();
                    imprimirMensajeExito("Todos los datos y la estructura del arbol fueron guardados en disco. Hasta luego!");
                    salirApp = true;
                    break;
            }
        } while (opcion != 0 && sesionActiva);
    }
}

// Menu de seguridad y cuentas de usuario

void InterfazUI::menuSeguridad() {
    int opc = -1;
    bool esAdmin = (usuarioActual.getRol() == "ADMINISTRADOR");
    int maxOpc = esAdmin ? 5 : 2;

    do {
        imprimirBanner("SEGURIDAD Y SESION");

        std::cout << "  " << TURQUESA << "┌" << repetir("─", ANCHO_PANEL) << "┐" << RESET << "\n";
        imprimirLineaCaja(CIAN + NEGRITA + "CUENTA ACTIVA: " + BLANCO + usuarioActual.getUsername() +
                          GRIS + " (" + usuarioActual.getNombreCompleto() + " - " + usuarioActual.getRol() + ")" + RESET);
        std::cout << "  " << TURQUESA << "├" << repetir("─", ANCHO_PANEL) << "┤" << RESET << "\n";
        imprimirOpcionMenu("1", "Cambiar mi contrasena", "Actualizar la clave de acceso de la sesion actual");
        imprimirOpcionMenu("2", "Cerrar sesion", "Salir de la cuenta actual y volver al inicio de sesion", AMARILLO);
        if (esAdmin) {
            std::cout << "  " << TURQUESA << "├" << repetir("─", ANCHO_PANEL) << "┤" << RESET << "\n";
            imprimirLineaCaja(MAGENTA + NEGRITA + "ADMINISTRACION DE OPERADORES (Solo Administrador)" + RESET);
            imprimirOpcionMenu("3", "Listar operadores", "Consultar todas las cuentas registradas y su estado", MAGENTA);
            imprimirOpcionMenu("4", "Crear nuevo operador", "Dar de alta una nueva cuenta de recepcion o admin", MAGENTA);
            imprimirOpcionMenu("5", "Habilitar / Deshabilitar", "Activar o bloquear el acceso de un operador", MAGENTA);
        }
        std::cout << "  " << TURQUESA << "├" << repetir("─", ANCHO_PANEL) << "┤" << RESET << "\n";
        imprimirOpcionMenu("0", "Volver al panel principal", "Regresar al menu principal", ROJO);
        std::cout << "  " << TURQUESA << "└" << repetir("─", ANCHO_PANEL) << "┘" << RESET << "\n\n";

        imprimirBarraAtajos();
        opc = leerEntero("  " + CIAN + "▸ " + BLANCO + "Seleccione una opcion [0-" + std::to_string(maxOpc) + "]: " + RESET, 0, maxOpc);

        switch (opc) {
            case 1: vistaCambiarContrasena(); break;
            case 2:
                if (confirmarAccion("  " + AMARILLO + "¿Confirma que desea cerrar la sesion actual?" + RESET)) {
                    servicio.guardarDatos();
                    sesionActiva = false;
                    imprimirMensajeAviso("Sesion cerrada correctamente. Redirigiendo a la pantalla de acceso...");
                    pausar();
                    return;
                }
                break;
            case 3: if (esAdmin) vistaListarUsuarios(); break;
            case 4: if (esAdmin) vistaAltaUsuario(); break;
            case 5: if (esAdmin) vistaCambiarEstadoUsuario(); break;
        }
    } while (opc != 0 && sesionActiva);
}

void InterfazUI::vistaCambiarContrasena() {
    imprimirBanner("CAMBIO DE CONTRASENA");
    imprimirBarraAtajos("Ingrese 0 o presione [ESC] en cualquier paso para cancelar");

    std::string actual = leerContrasena("  ▸ Contrasena actual (o 0/ESC para cancelar): ", true);
    if (actual == "0") return;

    std::string nueva = leerContrasena("  ▸ Nueva contrasena (4 a 32 caracteres, sin espacios): ", true);
    if (nueva == "0") return;

    std::string confirmar = leerContrasena("  ▸ Repita la nueva contrasena: ", true);
    if (confirmar == "0") return;

    if (nueva != confirmar) {
        imprimirMensajeError("Las contrasenas nuevas no coinciden. No se realizaron cambios.");
        pausar();
        return;
    }

    try {
        servicio.cambiarContrasena(usuarioActual.getUsername(), actual, nueva);
        imprimirMensajeExito("Su contrasena se actualizo y resguardo correctamente.");
    } catch (const ClinicaException& e) {
        imprimirMensajeError(e.what());
    }
    pausar();
}

void InterfazUI::vistaListarUsuarios() {
    imprimirBanner("OPERADORES REGISTRADOS");
    mostrarTablaUsuarios();
    pausar();
}

void InterfazUI::vistaAltaUsuario() {
    imprimirBanner("ALTA DE NUEVO OPERADOR");
    imprimirBarraAtajos("Complete los datos del nuevo operador  •  [0] o [ESC] para cancelar");

    std::string username;
    bool errUsr = false;
    while (true) {
        username = leerUsuario("  ▸ Nombre de usuario (ej: m.lopez, recepcion2): ", true);
        if (username == "0") return;
        if (servicio.buscarUsuarioPorUsername(username) != nullptr) {
            mostrarErrorBucle("[✕] El usuario '" + username + "' ya existe. Elija otro nombre.", errUsr);
        } else {
            break;
        }
    }

    std::string nombre = leerNombreOApellido("  ▸ Nombre y Apellido del operador: ", true);
    if (nombre == "0") return;

    std::cout << "\n  " << BLANCO << "Seleccione el perfil de acceso:" << RESET << "\n";
    std::cout << "    " << AMARILLO << "[1]" << RESET << " RECEPCION     " << GRIS << "(Gestion de medicos, pacientes, turnos y reportes)\n" << RESET;
    std::cout << "    " << MAGENTA << "[2]" << RESET << " ADMINISTRADOR " << GRIS << "(Acceso total + gestion de operadores)\n" << RESET;
    std::cout << "    " << ROJO << "[0]" << RESET << " Cancelar\n\n";
    int rolOpc = leerEntero("  ▸ Perfil [0-2]: ", 0, 2);
    if (rolOpc == 0) return;
    std::string rol = (rolOpc == 2) ? "ADMINISTRADOR" : "RECEPCION";

    std::string clave = leerContrasena("  ▸ Contrasena inicial (4 a 32 caracteres): ", true);
    if (clave == "0") return;

    std::string clave2 = leerContrasena("  ▸ Confirme la contrasena: ", true);
    if (clave2 == "0") return;

    if (clave != clave2) {
        imprimirMensajeError("Las contrasenas ingresadas no coinciden. Operacion cancelada.");
        pausar();
        return;
    }

    try {
        servicio.agregarUsuario(username, clave, nombre, rol);
        imprimirMensajeExito("Operador '" + username + "' (" + rol + ") creado exitosamente.");
    } catch (const ClinicaException& e) {
        imprimirMensajeError(e.what());
    }
    pausar();
}

void InterfazUI::vistaCambiarEstadoUsuario() {
    imprimirBanner("HABILITAR / DESHABILITAR OPERADOR");
    mostrarTablaUsuarios();
    std::cout << "\n";
    imprimirBarraAtajos("Ingrese el ID del operador a modificar  •  [0] o [ESC] para volver atras");

    int id = 0;
    Usuario* u = nullptr;
    bool errId = false;
    while (true) {
        id = leerEntero("  ▸ ID de operador (o 0/ESC para volver): ", 0, 99999);
        if (id == 0) return;
        u = servicio.buscarUsuarioPorId(id);
        if (!u) {
            mostrarErrorBucle("[✕] No existe ningun operador con el ID " + std::to_string(id) + ".", errId);
        } else {
            break;
        }
    }

    bool nuevoEstado = !u->isActivo();
    std::string accion = nuevoEstado ? "HABILITAR" : "DESHABILITAR";
    if (confirmarAccion("  ¿Confirma que desea " + accion + " al usuario '" + u->getUsername() + "'?")) {
        try {
            servicio.cambiarEstadoUsuario(id, nuevoEstado, usuarioActual.getUsername());
            imprimirMensajeExito("La cuenta '" + u->getUsername() + "' paso a estado " + (nuevoEstado ? "ACTIVO." : "INACTIVO."));
        } catch (const ClinicaException& e) {
            imprimirMensajeError(e.what());
        }
    } else {
        imprimirMensajeAviso("Operacion cancelada por el usuario.");
    }
    pausar();
}

// =========================================================================
// PUNTO 3 - MENU ABML / CRUD DE MEDICOS (Incluye baja logica y reactivacion)
// =========================================================================
// Seccion de medicos

void InterfazUI::menuMedicos() {
    int opc = -1;
    do {
        imprimirBanner("MODULO DE STAFF MEDICO");

        std::cout << "  " << TURQUESA << "┌" << repetir("─", ANCHO_PANEL) << "┐" << RESET << "\n";
        imprimirLineaCaja(CIAN + NEGRITA + "GESTION DE PROFESIONALES" + RESET);
        std::cout << "  " << TURQUESA << "├" << repetir("─", ANCHO_PANEL) << "┤" << RESET << "\n";
        imprimirOpcionMenu("1", "Registrar nuevo medico", "Alta con validacion en tiempo real de DNI y matricula");
        imprimirOpcionMenu("2", "Modificar datos de medico", "Actualizar telefono, matricula o especialidad medica");
        imprimirOpcionMenu("3", "Baja logica de medico", "Desactivar profesional sin perder historial de turnos");
        imprimirOpcionMenu("4", "Reactivar medico", "Habilitar nuevamente a un profesional dado de baja");
        imprimirOpcionMenu("5", "Listar staff completo", "Visualizar nomina completa de medicos activos y de baja");
        imprimirOpcionMenu("6", "Buscar medico", "Localizar ficha profesional por ID interno o DNI");
        std::cout << "  " << TURQUESA << "├" << repetir("─", ANCHO_PANEL) << "┤" << RESET << "\n";
        imprimirOpcionMenu("0", "Volver al panel principal", "Regresar al menu principal", ROJO);
        std::cout << "  " << TURQUESA << "└" << repetir("─", ANCHO_PANEL) << "┘" << RESET << "\n\n";

        imprimirBarraAtajos();
        opc = leerEntero("  " + CIAN + "▸ " + BLANCO + "Seleccione una opcion [0-6]: " + RESET, 0, 6);

        switch (opc) {
            case 1: vistaAltaMedico(); break;
            case 2: vistaModificarMedico(); break;
            case 3: vistaBajaMedico(); break;
            case 4: vistaReactivarMedico(); break;
            case 5: vistaListarMedicos(); break;
            case 6: vistaBuscarMedico(); break;
        }
    } while (opc != 0);
}

void InterfazUI::vistaAltaMedico() {
    imprimirBanner("ALTA DE NUEVO PROFESIONAL");
    imprimirBarraAtajos("Complete los datos del medico paso a paso  •  [0] o [ESC] para cancelar");

    // Chequeamos el DNI apenas lo escribe para avisarle si ya esta cargado
    std::string dni;
    Paciente* pacMismoDni = nullptr;
    bool errDni = false;
    while (true) {
        dni = leerDNI("  ▸ DNI (7 u 8 digitos sin puntos): ", true);
        if (dni == "0") {
            imprimirMensajeAviso("Operacion cancelada.");
            pausar();
            return;
        }

        Medico* existente = servicio.buscarMedicoPorDni(dni);
        if (existente != nullptr) {
            mostrarErrorBucle("[✕] El DNI " + dni + " ya pertenece a Dr/a. " + existente->getApellido() +
                              " (" + (existente->isActivo() ? "Activo" : "Baja") + "). Ingrese otro.", errDni);
            continue;
        }

        // Si ya figura como paciente, revisamos que tenga edad valida para medico
        pacMismoDni = servicio.buscarPacientePorDni(dni);
        if (pacMismoDni != nullptr && !esEdadValida(pacMismoDni->getEdad(), 22, 90)) {
            mostrarErrorBucle("[✕] DNI de paciente " + pacMismoDni->getApellido() + " (" +
                              std::to_string(pacMismoDni->getEdad()) + " anos): no puede ser medico (min 22).", errDni);
            pacMismoDni = nullptr;
            continue;
        }
        break;
    }

    std::string nombre, apellido;
    int edad = 0;
    if (pacMismoDni != nullptr) {
        nombre = pacMismoDni->getNombre();
        apellido = pacMismoDni->getApellido();
        edad = pacMismoDni->getEdad();
        std::cout << "  " << AZUL << "[i] Persona ya registrada en Pacientes: se cargan automaticamente "
                  << apellido << ", " << nombre << " (" << edad << " anos) para mantener coherencia.\n" << RESET;
    } else {
        nombre = leerNombreOApellido("  ▸ Nombre/s (admite 2 nombres, ej: Juan Carlos): ", true);
        if (nombre == "0") { imprimirMensajeAviso("Operacion cancelada."); pausar(); return; }

        apellido = leerNombreOApellido("  ▸ Apellido/s (admite 2 apellidos, ej: Perez Garcia): ", true);
        if (apellido == "0") { imprimirMensajeAviso("Operacion cancelada."); pausar(); return; }

        edad = leerEdad("  ▸ Edad del medico", 22, 90, true);
        if (edad == -1) { imprimirMensajeAviso("Operacion cancelada."); pausar(); return; }
    }

    std::string telefono = leerTelefono("  ▸ Telefono de contacto (ej: 1144556677): ", true);
    if (telefono == "0") { imprimirMensajeAviso("Operacion cancelada."); pausar(); return; }

    // Chequeamos la matricula apenas la escribe; el "MN-" ya aparece escrito solo
    std::string matricula;
    bool errMat = false;
    while (true) {
        matricula = leerMatricula("  ▸ Matricula (ingrese solo el numero, ej 45120 | 0/ESC cancela): ", true);
        if (matricula == "0") { imprimirMensajeAviso("Operacion cancelada."); pausar(); return; }

        Medico* existenteMat = servicio.buscarMedicoPorMatricula(matricula);
        if (existenteMat != nullptr) {
            mostrarErrorBucle("[✕] La matricula " + matricula + " ya pertenece a Dr/a. " + existenteMat->getApellido() + ". Ingrese otra.", errMat);
        } else {
            break;
        }
    }

    // Mostramos las especialidades que ya estan cargadas para ayudarlo a escribirlas igual
    auto esps = servicio.obtenerEspecialidadesDisponibles();
    if (!esps.empty()) {
        std::cout << "\n  " << GRIS << "Especialidades actuales en la clinica: ";
        for (size_t i = 0; i < esps.size(); ++i) {
            std::cout << AZUL << esps[i] << GRIS << (i + 1 < esps.size() ? ", " : "");
        }
        std::cout << RESET << "\n";
    }

    std::string especialidad = leerEspecialidad("  ▸ Especialidad medica (ej: Cardiologia, Pediatria): ", true);
    if (especialidad == "0") { imprimirMensajeAviso("Operacion cancelada."); pausar(); return; }

    try {
        servicio.agregarMedico(dni, nombre, apellido, edad, telefono, matricula, especialidad);
        imprimirMensajeExito("Profesional Dr/a. " + apellido + ", " + nombre + " (" + especialidad + ") registrado exitosamente.");
    } catch (const ClinicaException& e) {
        imprimirMensajeError(e.what());
    }

    pausar();
}

void InterfazUI::vistaModificarMedico() {
    imprimirBanner("MODIFICACION DE PROFESIONAL");
    mostrarTablaMedicos("STAFF MEDICO REGISTRADO");
    std::cout << "\n";
    imprimirBarraAtajos("Ingrese el ID del medico a modificar  •  [0] o [ESC] para volver atras");

    int id = 0;
    Medico* m = nullptr;
    bool errId = false;
    while (true) {
        id = leerEntero("  ▸ ID del medico (o 0/ESC para volver): ", 0, 99999);
        if (id == 0) return;

        m = servicio.buscarMedicoPorId(id);
        if (!m) {
            mostrarErrorBucle("[✕] No existe ningun medico con el ID " + std::to_string(id) + ". Verifique la tabla superior.", errId);
        } else {
            break;
        }
    }

    std::cout << "\n";
    m->mostrarDatos();

    if (!m->isActivo()) {
        imprimirMensajeAviso("El profesional se encuentra actualmente en BAJA LOGICA.");
        if (!confirmarAccion("  ¿Desea modificar sus datos de todas formas?")) {
            return;
        }
    }

    std::cout << "\n  " << CIAN << NEGRITA << "Ingrese los nuevos datos (0 o ESC para cancelar):" << RESET << "\n";
    int nuevaEdad = leerEdad("  ▸ Nueva Edad del medico", 22, 90, true);
    if (nuevaEdad == -1) { imprimirMensajeAviso("Operacion cancelada."); pausar(); return; }

    std::string nuevoTel = leerTelefono("  ▸ Nuevo Telefono (ej: 1144556677): ", true);
    if (nuevoTel == "0") { imprimirMensajeAviso("Operacion cancelada."); pausar(); return; }

    std::string nuevaMat;
    bool errMat = false;
    while (true) {
        nuevaMat = leerMatricula("  ▸ Nueva Matricula (solo el numero, ej 45120 | 0/ESC cancela): ", true);
        if (nuevaMat == "0") { imprimirMensajeAviso("Operacion cancelada."); pausar(); return; }

        Medico* existenteMat = servicio.buscarMedicoPorMatricula(nuevaMat);
        if (existenteMat != nullptr && existenteMat->getId() != id) {
            mostrarErrorBucle("[✕] La matricula " + nuevaMat + " ya pertenece a Dr/a. " + existenteMat->getApellido() + ". Ingrese otra.", errMat);
        } else {
            break;
        }
    }

    std::string nuevaEsp = leerEspecialidad("  ▸ Nueva Especialidad (ej: Cardiologia, Pediatria): ", true);
    if (nuevaEsp == "0") { imprimirMensajeAviso("Operacion cancelada."); pausar(); return; }

    try {
        servicio.modificarMedico(id, nuevaEdad, nuevoTel, nuevaMat, nuevaEsp);
        imprimirMensajeExito("Datos del profesional actualizados correctamente.");
    } catch (const ClinicaException& e) {
        imprimirMensajeError(e.what());
    }

    pausar();
}

void InterfazUI::vistaBajaMedico() {
    imprimirBanner("BAJA LOGICA DE PROFESIONAL");
    mostrarTablaMedicos("STAFF MEDICO REGISTRADO");
    std::cout << "\n";
    imprimirBarraAtajos("Ingrese el ID del medico a dar de baja  •  [0] o [ESC] para volver atras");

    int id = 0;
    Medico* m = nullptr;
    bool errId = false;
    while (true) {
        id = leerEntero("  ▸ ID del medico (o 0/ESC para volver): ", 0, 99999);
        if (id == 0) return;

        m = servicio.buscarMedicoPorId(id);
        if (!m) {
            mostrarErrorBucle("[✕] No existe ningun medico con el ID " + std::to_string(id) + ".", errId);
        } else {
            break;
        }
    }

    std::cout << "\n";
    m->mostrarDatos();

    if (!m->isActivo()) {
        imprimirMensajeAviso("Dr/a. " + m->getApellido() + " ya se encuentra en BAJA LOGICA. Use 'Reactivar medico' si desea habilitarlo.");
        pausar();
        return;
    }

    int pendMed = servicio.contarTurnosPendientesMedico(id);
    if (pendMed > 0) {
        imprimirMensajeError("No se puede dar de baja a Dr/a. " + m->getApellido() +
                             " porque tiene " + std::to_string(pendMed) + " turno(s) PENDIENTE(S). Cancele o reprograme esos turnos primero.");
        pausar();
        return;
    }

    if (confirmarAccion("\n  ¿Confirma aplicar la baja logica a Dr/a. " + m->getApellido() + "?")) {
        try {
            servicio.bajaLogicaMedico(id);
            imprimirMensajeExito("Baja logica aplicada a Dr/a. " + m->getApellido() + ". Ya no podra recibir nuevos turnos.");
        } catch (const ClinicaException& e) {
            imprimirMensajeError(e.what());
        }
    } else {
        imprimirMensajeAviso("Operacion cancelada.");
    }

    pausar();
}

void InterfazUI::vistaReactivarMedico() {
    imprimirBanner("REACTIVACION DE PROFESIONAL");
    mostrarTablaMedicos("STAFF MEDICO REGISTRADO");
    std::cout << "\n";
    imprimirBarraAtajos("Ingrese el ID del medico a reactivar  •  [0] o [ESC] para volver atras");

    int id = 0;
    Medico* m = nullptr;
    bool errId = false;
    while (true) {
        id = leerEntero("  ▸ ID del medico (o 0/ESC para volver): ", 0, 99999);
        if (id == 0) return;

        m = servicio.buscarMedicoPorId(id);
        if (!m) {
            mostrarErrorBucle("[✕] No existe ningun medico con el ID " + std::to_string(id) + ".", errId);
        } else {
            break;
        }
    }

    std::cout << "\n";
    m->mostrarDatos();

    if (m->isActivo()) {
        imprimirMensajeAviso("Dr/a. " + m->getApellido() + " ya se encuentra ACTIVO en el sistema.");
        pausar();
        return;
    }

    if (confirmarAccion("\n  ¿Confirma reactivar a Dr/a. " + m->getApellido() + "?")) {
        try {
            servicio.reactivarMedico(id);
            imprimirMensajeExito("Dr/a. " + m->getApellido() + " fue reactivado y vuelve a estar disponible en agenda.");
        } catch (const ClinicaException& e) {
            imprimirMensajeError(e.what());
        }
    } else {
        imprimirMensajeAviso("Operacion cancelada.");
    }

    pausar();
}

void InterfazUI::vistaListarMedicos() {
    imprimirBanner("NOMINA COMPLETA DE PROFESIONALES");
    mostrarTablaMedicos("HISTORIAL COMPLETO DE MEDICOS", false);
    pausar();
}

void InterfazUI::vistaBuscarMedico() {
    imprimirBanner("BUSQUEDA DE PROFESIONAL");
    std::cout << "  " << TURQUESA << "┌" << repetir("─", ANCHO_PANEL) << "┐" << RESET << "\n";
    imprimirOpcionMenu("1", "Buscar por ID interno", "Ver tabla y seleccionar por numero identificador");
    imprimirOpcionMenu("2", "Buscar por numero de DNI", "Consulta directa por documento sin puntos");
    imprimirOpcionMenu("0", "Volver atras", "Regresar al modulo de medicos", ROJO);
    std::cout << "  " << TURQUESA << "└" << repetir("─", ANCHO_PANEL) << "┘" << RESET << "\n\n";

    int opc = leerEntero("  ▸ Seleccione criterio [0-2]: ", 0, 2);
    if (opc == 0) return;

    Medico* m = nullptr;
    if (opc == 1) {
        std::cout << "\n";
        mostrarTablaMedicos("NOMINA DISPONIBLE", false);
        std::cout << "\n";
        bool errId = false;
        while (true) {
            int id = leerEntero("  ▸ Ingrese ID (o 0/ESC para volver): ", 0, 99999);
            if (id == 0) return;
            m = servicio.buscarMedicoPorId(id);
            if (!m) {
                mostrarErrorBucle("[✕] No existe ningun medico con el ID " + std::to_string(id) + ".", errId);
            } else {
                break;
            }
        }
    } else {
        std::string dni = leerDNI("\n  ▸ Ingrese DNI sin puntos (o 0/ESC para volver): ", true);
        if (dni == "0") return;
        m = servicio.buscarMedicoPorDni(dni);
    }

    if (m) {
        std::cout << "\n";
        m->mostrarDatos();
    } else {
        imprimirMensajeError("No se encontro ningun profesional con el criterio ingresado.");
    }

    pausar();
}

// =========================================================================
// PUNTO 3 - MENU ABML / CRUD DE PACIENTES (Incluye baja logica y reactivacion)
// =========================================================================
// Seccion de pacientes

void InterfazUI::menuPacientes() {
    int opc = -1;
    do {
        imprimirBanner("MODULO DE PACIENTES");

        std::cout << "  " << TURQUESA << "┌" << repetir("─", ANCHO_PANEL) << "┐" << RESET << "\n";
        imprimirLineaCaja(CIAN + NEGRITA + "GESTION DEL PADRON DE PACIENTES" + RESET);
        std::cout << "  " << TURQUESA << "├" << repetir("─", ANCHO_PANEL) << "┤" << RESET << "\n";
        imprimirOpcionMenu("1", "Registrar nuevo paciente", "Alta con validacion en tiempo real de DNI y cobertura");
        imprimirOpcionMenu("2", "Modificar datos de paciente", "Actualizar telefono, obra social o nro de afiliado");
        imprimirOpcionMenu("3", "Baja logica de paciente", "Inactivar ficha conservando el historial de consultas");
        imprimirOpcionMenu("4", "Reactivar paciente", "Volver a habilitar a un paciente en el padron");
        imprimirOpcionMenu("5", "Listar padron completo", "Visualizar tabla de pacientes activos e inactivos");
        imprimirOpcionMenu("6", "Buscar paciente", "Localizar ficha por ID interno o numero de DNI");
        std::cout << "  " << TURQUESA << "├" << repetir("─", ANCHO_PANEL) << "┤" << RESET << "\n";
        imprimirOpcionMenu("0", "Volver al panel principal", "Regresar al menu principal", ROJO);
        std::cout << "  " << TURQUESA << "└" << repetir("─", ANCHO_PANEL) << "┘" << RESET << "\n\n";

        imprimirBarraAtajos();
        opc = leerEntero("  " + CIAN + "▸ " + BLANCO + "Seleccione una opcion [0-6]: " + RESET, 0, 6);

        switch (opc) {
            case 1: vistaAltaPaciente(); break;
            case 2: vistaModificarPaciente(); break;
            case 3: vistaBajaPaciente(); break;
            case 4: vistaReactivarPaciente(); break;
            case 5: vistaListarPacientes(); break;
            case 6: vistaBuscarPaciente(); break;
        }
    } while (opc != 0);
}

void InterfazUI::vistaAltaPaciente() {
    imprimirBanner("ALTA DE NUEVO PACIENTE");
    imprimirBarraAtajos("Complete los datos del paciente paso a paso  •  [0] o [ESC] para cancelar");

    // Chequeamos el DNI apenas lo escribe para avisarle si ya esta cargado
    std::string dni;
    Medico* medMismoDni = nullptr;
    bool errDni = false;
    while (true) {
        dni = leerDNI("  ▸ DNI (7 u 8 digitos sin puntos): ", true);
        if (dni == "0") { imprimirMensajeAviso("Operacion cancelada."); pausar(); return; }

        Paciente* existente = servicio.buscarPacientePorDni(dni);
        if (existente != nullptr) {
            mostrarErrorBucle("[✕] El DNI " + dni + " ya pertenece a " + existente->getApellido() +
                              " (" + (existente->isActivo() ? "Activo" : "Baja") + "). Ingrese otro.", errDni);
        } else {
            medMismoDni = servicio.buscarMedicoPorDni(dni);
            break;
        }
    }

    std::string nombre, apellido;
    int edad = 0;
    if (medMismoDni != nullptr) {
        nombre = medMismoDni->getNombre();
        apellido = medMismoDni->getApellido();
        edad = medMismoDni->getEdad();
        std::cout << "  " << AZUL << "[i] Persona ya registrada en Staff Medico: se cargan automaticamente "
                  << apellido << ", " << nombre << " (" << edad << " anos) para mantener coherencia.\n" << RESET;
    } else {
        nombre = leerNombreOApellido("  ▸ Nombre/s (admite 2 nombres, ej: Maria Belen): ", true);
        if (nombre == "0") { imprimirMensajeAviso("Operacion cancelada."); pausar(); return; }

        apellido = leerNombreOApellido("  ▸ Apellido/s (admite 2 apellidos, ej: Gonzalez Ruiz): ", true);
        if (apellido == "0") { imprimirMensajeAviso("Operacion cancelada."); pausar(); return; }

        edad = leerEdad("  ▸ Edad del paciente", 1, 105, true);
        if (edad == -1) { imprimirMensajeAviso("Operacion cancelada."); pausar(); return; }
    }

    std::string telefono = leerTelefono("  ▸ Telefono de contacto (ej: 1167891234): ", true);
    if (telefono == "0") { imprimirMensajeAviso("Operacion cancelada."); pausar(); return; }

    std::string obraSocial = leerObraSocial("  ▸ Obra Social / Prepaga (ej: OSDE, PAMI, Swiss Medical, Particular): ", true);
    if (obraSocial == "0") { imprimirMensajeAviso("Operacion cancelada."); pausar(); return; }

    std::string nroAfiliado;
    if (aMinusculasAscii(obraSocial) == "particular") {
        nroAfiliado = "S/N";
        std::cout << "  " << AZUL << "[i] Cobertura Particular detectada: Nro de Afiliado asignado automaticamente como 'S/N'." << RESET << "\n";
    } else {
        bool errAf = false;
        while (true) {
            nroAfiliado = leerNumeroAfiliado("  ▸ Nro de Afiliado de " + obraSocial + " (ej: 210-987654-1): ", true);
            if (nroAfiliado == "0") { imprimirMensajeAviso("Operacion cancelada."); pausar(); return; }
            if (aMayusculasAscii(nroAfiliado) == "S/N") {
                mostrarErrorBucle("[✕] Con Obra Social (" + obraSocial + ") debe ingresar su credencial, no 'S/N'.", errAf);
            } else {
                break;
            }
        }
    }

    try {
        servicio.agregarPaciente(dni, nombre, apellido, edad, telefono, obraSocial, nroAfiliado);
        imprimirMensajeExito("Paciente " + apellido + ", " + nombre + " registrado exitosamente en el padron.");
    } catch (const ClinicaException& e) {
        imprimirMensajeError(e.what());
    }

    pausar();
}

void InterfazUI::vistaModificarPaciente() {
    imprimirBanner("MODIFICACION DE PACIENTE");
    mostrarTablaPacientes("PADRON DE PACIENTES");
    std::cout << "\n";
    imprimirBarraAtajos("Ingrese el ID del paciente a modificar  •  [0] o [ESC] para volver atras");

    int id = 0;
    Paciente* p = nullptr;
    bool errId = false;
    while (true) {
        id = leerEntero("  ▸ ID del paciente (o 0/ESC para volver): ", 0, 99999);
        if (id == 0) return;

        p = servicio.buscarPacientePorId(id);
        if (!p) {
            mostrarErrorBucle("[✕] No existe ningun paciente con el ID " + std::to_string(id) + ".", errId);
        } else {
            break;
        }
    }

    std::cout << "\n";
    p->mostrarDatos();

    if (!p->isActivo()) {
        imprimirMensajeAviso("El paciente se encuentra en estado de BAJA LOGICA.");
        if (!confirmarAccion("  ¿Desea modificar sus datos igualmente?")) {
            return;
        }
    }

    std::cout << "\n  " << CIAN << NEGRITA << "Ingrese los nuevos datos (0 o ESC para cancelar):" << RESET << "\n";
    int nuevaEdad = leerEdad("  ▸ Nueva Edad del paciente", 1, 105, true);
    if (nuevaEdad == -1) { imprimirMensajeAviso("Operacion cancelada."); pausar(); return; }

    std::string tel = leerTelefono("  ▸ Nuevo Telefono (ej: 1167891234): ", true);
    if (tel == "0") { imprimirMensajeAviso("Operacion cancelada."); pausar(); return; }

    std::string os = leerObraSocial("  ▸ Nueva Obra Social (ej: OSDE, PAMI, Particular): ", true);
    if (os == "0") { imprimirMensajeAviso("Operacion cancelada."); pausar(); return; }

    std::string af;
    if (aMinusculasAscii(os) == "particular") {
        af = "S/N";
        std::cout << "  " << AZUL << "[i] Cobertura Particular: Nro de Afiliado establecido como 'S/N'." << RESET << "\n";
    } else {
        bool errAf = false;
        while (true) {
            af = leerNumeroAfiliado("  ▸ Nuevo Nro de Afiliado de " + os + " (ej: 210-987654-1): ", true);
            if (af == "0") { imprimirMensajeAviso("Operacion cancelada."); pausar(); return; }
            if (aMayusculasAscii(af) == "S/N") {
                mostrarErrorBucle("[✕] Con Obra Social (" + os + ") debe ingresar su credencial, no 'S/N'.", errAf);
            } else {
                break;
            }
        }
    }

    try {
        servicio.modificarPaciente(id, nuevaEdad, tel, os, af);
        imprimirMensajeExito("Datos del paciente actualizados correctamente.");
    } catch (const ClinicaException& e) {
        imprimirMensajeError(e.what());
    }

    pausar();
}

void InterfazUI::vistaBajaPaciente() {
    imprimirBanner("BAJA LOGICA DE PACIENTE");
    mostrarTablaPacientes("PADRON DE PACIENTES");
    std::cout << "\n";
    imprimirBarraAtajos("Ingrese el ID del paciente a dar de baja  •  [0] o [ESC] para volver atras");

    int id = 0;
    Paciente* p = nullptr;
    bool errId = false;
    while (true) {
        id = leerEntero("  ▸ ID del paciente (o 0/ESC para volver): ", 0, 99999);
        if (id == 0) return;

        p = servicio.buscarPacientePorId(id);
        if (!p) {
            mostrarErrorBucle("[✕] No existe ningun paciente con el ID " + std::to_string(id) + ".", errId);
        } else {
            break;
        }
    }

    std::cout << "\n";
    p->mostrarDatos();

    if (!p->isActivo()) {
        imprimirMensajeAviso("El paciente " + p->getApellido() + ", " + p->getNombre() + " ya se encuentra en BAJA LOGICA.");
        pausar();
        return;
    }

    int pendPac = servicio.contarTurnosPendientesPaciente(id);
    if (pendPac > 0) {
        imprimirMensajeError("No se puede dar de baja al paciente " + p->getApellido() +
                             " porque tiene " + std::to_string(pendPac) + " turno(s) PENDIENTE(S). Cancele esos turnos primero.");
        pausar();
        return;
    }

    if (confirmarAccion("\n  ¿Confirma aplicar la baja logica a " + p->getApellido() + ", " + p->getNombre() + "?")) {
        try {
            servicio.bajaLogicaPaciente(id);
            imprimirMensajeExito("Baja logica aplicada correctamente al paciente.");
        } catch (const ClinicaException& e) {
            imprimirMensajeError(e.what());
        }
    } else {
        imprimirMensajeAviso("Operacion cancelada.");
    }

    pausar();
}

void InterfazUI::vistaReactivarPaciente() {
    imprimirBanner("REACTIVACION DE PACIENTE");
    mostrarTablaPacientes("PADRON DE PACIENTES");
    std::cout << "\n";
    imprimirBarraAtajos("Ingrese el ID del paciente a reactivar  •  [0] o [ESC] para volver atras");

    int id = 0;
    Paciente* p = nullptr;
    bool errId = false;
    while (true) {
        id = leerEntero("  ▸ ID del paciente (o 0/ESC para volver): ", 0, 99999);
        if (id == 0) return;

        p = servicio.buscarPacientePorId(id);
        if (!p) {
            mostrarErrorBucle("[✕] No existe ningun paciente con el ID " + std::to_string(id) + ".", errId);
        } else {
            break;
        }
    }

    std::cout << "\n";
    p->mostrarDatos();

    if (p->isActivo()) {
        imprimirMensajeAviso("El paciente " + p->getApellido() + ", " + p->getNombre() + " ya se encuentra ACTIVO.");
        pausar();
        return;
    }

    if (confirmarAccion("\n  ¿Confirma reactivar al paciente " + p->getApellido() + ", " + p->getNombre() + "?")) {
        try {
            servicio.reactivarPaciente(id);
            imprimirMensajeExito("El paciente fue reactivado y vuelve a estar habilitado para solicitar turnos.");
        } catch (const ClinicaException& e) {
            imprimirMensajeError(e.what());
        }
    } else {
        imprimirMensajeAviso("Operacion cancelada.");
    }

    pausar();
}

void InterfazUI::vistaListarPacientes() {
    imprimirBanner("PADRON COMPLETO DE PACIENTES");
    mostrarTablaPacientes("HISTORIAL COMPLETO DE PACIENTES", false);
    pausar();
}

void InterfazUI::vistaBuscarPaciente() {
    imprimirBanner("BUSQUEDA DE PACIENTE");
    std::cout << "  " << TURQUESA << "┌" << repetir("─", ANCHO_PANEL) << "┐" << RESET << "\n";
    imprimirOpcionMenu("1", "Buscar por ID interno", "Ver padron y elegir por numero identificador");
    imprimirOpcionMenu("2", "Buscar por numero de DNI", "Consulta directa por documento sin puntos");
    imprimirOpcionMenu("0", "Volver atras", "Regresar al modulo de pacientes", ROJO);
    std::cout << "  " << TURQUESA << "└" << repetir("─", ANCHO_PANEL) << "┘" << RESET << "\n\n";

    int opc = leerEntero("  ▸ Seleccione criterio [0-2]: ", 0, 2);
    if (opc == 0) return;

    Paciente* p = nullptr;
    if (opc == 1) {
        std::cout << "\n";
        mostrarTablaPacientes("PADRON DISPONIBLE", false);
        std::cout << "\n";
        bool errId = false;
        while (true) {
            int id = leerEntero("  ▸ Ingrese ID (o 0/ESC para volver): ", 0, 99999);
            if (id == 0) return;
            p = servicio.buscarPacientePorId(id);
            if (!p) {
                mostrarErrorBucle("[✕] No existe ningun paciente con el ID " + std::to_string(id) + ".", errId);
            } else {
                break;
            }
        }
    } else {
        std::string dni = leerDNI("\n  ▸ Ingrese DNI sin puntos (o 0/ESC para volver): ", true);
        if (dni == "0") return;
        p = servicio.buscarPacientePorDni(dni);
    }

    if (p) {
        std::cout << "\n";
        p->mostrarDatos();
    } else {
        imprimirMensajeError("No se encontro ningun paciente con los datos ingresados.");
    }

    pausar();
}

// =========================================================================
// PUNTO 3 y PUNTO 4 - MENU DE TURNOS (Asignar, cancelar, reprogramar, ABB)
// =========================================================================
// Seccion de turnos

void InterfazUI::menuTurnos() {
    int opc = -1;
    do {
        imprimirBanner("AGENDA Y CONTROL DE TURNOS");

        std::cout << "  " << TURQUESA << "┌" << repetir("─", ANCHO_PANEL) << "┐" << RESET << "\n";
        imprimirLineaCaja(CIAN + NEGRITA + "OPERACIONES DE AGENDA CLINICA" + RESET);
        std::cout << "  " << TURQUESA << "├" << repetir("─", ANCHO_PANEL) << "┤" << RESET << "\n";
        imprimirOpcionMenu("1", "Asignar nuevo turno", "Flujo guiado: Paciente -> Especialidad -> Medico");
        imprimirOpcionMenu("2", "Cancelar turno existente", "Anular reserva liberando el horario en agenda");
        imprimirOpcionMenu("3", "Reprogramar turno", "Cambiar fecha y hora con control de colisiones");
        imprimirOpcionMenu("4", "Cambiar estado de turno", "Actualizar estado: PENDIENTE, ATENDIDO o CANCELADO");
        imprimirOpcionMenu("5", "Listado cronologico", "Ver agenda completa ordenada mediante Arbol ABB");
        imprimirOpcionMenu("6", "Consultar turno por ID", "Ver ficha detallada de una reserva especifica");
        imprimirOpcionMenu("7", "Emitir comprobante oficial", "Imprimir ticket clinico mediante funcion friend");
        imprimirOpcionMenu("8", "Visualizar Arbol ABB", "Ver estructura jerarquica recursiva de turnos");
        std::cout << "  " << TURQUESA << "├" << repetir("─", ANCHO_PANEL) << "┤" << RESET << "\n";
        imprimirOpcionMenu("0", "Volver al panel principal", "Regresar al menu principal", ROJO);
        std::cout << "  " << TURQUESA << "└" << repetir("─", ANCHO_PANEL) << "┘" << RESET << "\n\n";

        imprimirBarraAtajos();
        opc = leerEntero("  " + CIAN + "▸ " + BLANCO + "Seleccione una opcion [0-8]: " + RESET, 0, 8);

        switch (opc) {
            case 1: vistaAsignarTurno(); break;
            case 2: vistaCancelarTurno(); break;
            case 3: vistaReprogramarTurno(); break;
            case 4: vistaCambiarEstadoTurno(); break;
            case 5: vistaListarTurnos(); break;
            case 6: vistaBuscarTurno(); break;
            case 7: vistaImprimirComprobante(); break;
            case 8: vistaVisualizarArbol(); break;
        }
    } while (opc != 0);
}

void InterfazUI::vistaAsignarTurno() {
    imprimirBanner("ASIGNACION DE NUEVO TURNO");

    // Antes de arrancar chequeamos que haya al menos un medico y un paciente activos
    auto especialidades = servicio.obtenerEspecialidadesDisponibles();
    if (especialidades.empty()) {
        imprimirMensajeError("No hay medicos activos con especialidades registradas. De de alta un profesional primero.");
        pausar();
        return;
    }

    int pacActivos = 0;
    for (const auto& p : servicio.getPacientes()) if (p.isActivo()) pacActivos++;
    if (pacActivos == 0) {
        imprimirMensajeError("No hay pacientes activos registrados en el padron. Registre un paciente primero.");
        pausar();
        return;
    }

    // Paso 1: elegir el paciente
    std::cout << "  " << BG_HEADER << " PASO 1/5 " << RESET << " " << BLANCO << NEGRITA
              << "Seleccione el paciente que solicita la consulta" << RESET << "\n\n";
    mostrarTablaPacientes("PACIENTES ACTIVOS HABILITADOS", true);
    std::cout << "\n";
    imprimirBarraAtajos("Ingrese el ID del paciente  •  [0] o [ESC] para cancelar la reserva");

    int idPac = 0;
    Paciente* pac = nullptr;
    bool errPac = false;
    while (true) {
        idPac = leerEntero("  ▸ ID del Paciente (o 0/ESC para cancelar): ", 0, 99999);
        if (idPac == 0) {
            imprimirMensajeAviso("Reserva de turno cancelada.");
            pausar();
            return;
        }

        pac = servicio.buscarPacientePorId(idPac);
        if (!pac) {
            mostrarErrorBucle("[✕] No existe ningun paciente con el ID " + std::to_string(idPac) + ". Verifique la lista.", errPac);
        } else if (!pac->isActivo()) {
            mostrarErrorBucle("[✕] El paciente " + pac->getApellido() + " esta en BAJA LOGICA. Elija uno activo.", errPac);
        } else {
            break;
        }
    }

    // Paso 2: elegir la especialidad medica
    imprimirBanner("ASIGNACION DE NUEVO TURNO");
    std::cout << "  " << VERDE << "[✓] Paciente: " << BLANCO << pac->getApellido() << ", " << pac->getNombre()
              << GRIS << "  (DNI " << pac->getDni() << " • " << pac->getEdad() << " anos • " << pac->getObraSocial() << ")" << RESET << "\n\n";

    std::cout << "  " << BG_HEADER << " PASO 2/5 " << RESET << " " << BLANCO << NEGRITA
              << "Elija la especialidad medica requerida" << RESET << "\n\n";

    std::cout << "  " << TURQUESA << "┌" << repetir("─", ANCHO_PANEL) << "┐" << RESET << "\n";
    imprimirLineaCaja(CIAN + NEGRITA + "ESPECIALIDADES MEDICAS DISPONIBLES EN CLINICA CENTRAL" + RESET);
    std::cout << "  " << TURQUESA << "├" << repetir("─", ANCHO_PANEL) << "┤" << RESET << "\n";

    for (size_t i = 0; i < especialidades.size(); ++i) {
        auto medsDeEsp = servicio.obtenerMedicosPorEspecialidad(especialidades[i]);
        std::string cantTexto = std::to_string(medsDeEsp.size()) +
                                (medsDeEsp.size() == 1 ? " profesional activo disponible" : " profesionales activos disponibles");
        imprimirOpcionMenu(std::to_string(i + 1), especialidades[i], cantTexto, AZUL);
    }

    int opcionVerTodos = static_cast<int>(especialidades.size()) + 1;
    std::cout << "  " << TURQUESA << "├" << repetir("─", ANCHO_PANEL) << "┤" << RESET << "\n";
    imprimirOpcionMenu(std::to_string(opcionVerTodos), "Ver todas las especialidades", "Mostrar listado completo de medicos activos sin filtrar", AMARILLO);
    imprimirOpcionMenu("0", "Cancelar reserva", "Volver al menu de gestion de turnos", ROJO);
    std::cout << "  " << TURQUESA << "└" << repetir("─", ANCHO_PANEL) << "┘" << RESET << "\n\n";

    std::string especialidadElegida;
    bool errEsp = false;
    while (true) {
        int opcEsp = leerEntero("  ▸ Seleccione Especialidad [0-" + std::to_string(opcionVerTodos) + "]: ", 0, opcionVerTodos);
        if (opcEsp == 0) {
            imprimirMensajeAviso("Reserva de turno cancelada.");
            pausar();
            return;
        }

        especialidadElegida = (opcEsp == opcionVerTodos) ? "" : especialidades[static_cast<size_t>(opcEsp - 1)];
        std::string errEdadEsp;
        if (!especialidadElegida.empty() && !servicio.esEdadCompatibleConEspecialidad(pac->getEdad(), especialidadElegida, errEdadEsp)) {
            mostrarErrorBucle("[✕] " + errEdadEsp, errEsp);
        } else {
            break;
        }
    }

    // Paso 3: elegir un medico de esa especialidad
    imprimirBanner("ASIGNACION DE NUEVO TURNO");
    std::cout << "  " << VERDE << "[✓] Paciente     : " << BLANCO << pac->getApellido() << ", " << pac->getNombre() << RESET << "\n";
    std::cout << "  " << VERDE << "[✓] Especialidad : " << AZUL << NEGRITA
              << (especialidadElegida.empty() ? "Todas (sin filtro)" : especialidadElegida) << RESET << "\n\n";

    std::cout << "  " << BG_HEADER << " PASO 3/5 " << RESET << " " << BLANCO << NEGRITA
              << "Seleccione el profesional que atendera el turno" << RESET << "\n\n";

    mostrarTablaMedicosFiltrada(especialidadElegida);
    std::cout << "\n";
    imprimirBarraAtajos("Ingrese el ID del medico de la tabla superior  •  [0] o [ESC] para cancelar");

    int idMed = 0;
    Medico* med = nullptr;
    bool errMed = false;
    while (true) {
        idMed = leerEntero("  ▸ ID del Profesional (o 0/ESC para cancelar): ", 0, 99999);
        if (idMed == 0) {
            imprimirMensajeAviso("Reserva de turno cancelada.");
            pausar();
            return;
        }

        med = servicio.buscarMedicoPorId(idMed);
        std::string errEdadMed;
        if (!med) {
            mostrarErrorBucle("[✕] No existe ningun medico con el ID " + std::to_string(idMed) + ".", errMed);
        } else if (!med->isActivo()) {
            mostrarErrorBucle("[✕] Dr/a. " + med->getApellido() + " esta en BAJA LOGICA. Elija uno activo.", errMed);
        } else if (!especialidadElegida.empty() && med->getEspecialidad() != especialidadElegida) {
            mostrarErrorBucle("[✕] Dr/a. " + med->getApellido() + " atiende " + med->getEspecialidad() + ", no " + especialidadElegida + ".", errMed);
        } else if (med->getDni() == pac->getDni()) {
            mostrarErrorBucle("[✕] Un profesional no puede sacarse turno para atenderse a si mismo.", errMed);
        } else if (!servicio.esEdadCompatibleConEspecialidad(pac->getEdad(), med->getEspecialidad(), errEdadMed)) {
            mostrarErrorBucle("[✕] " + errEdadMed, errMed);
        } else {
            break;
        }
    }

    // Paso 4: elegir fecha y hora chequeando que no este ocupado
    imprimirBanner("ASIGNACION DE NUEVO TURNO");
    std::cout << "  " << VERDE << "[✓] Paciente     : " << BLANCO << pac->getApellido() << ", " << pac->getNombre() << RESET << "\n";
    std::cout << "  " << VERDE << "[✓] Especialidad : " << AZUL << NEGRITA << med->getEspecialidad() << RESET << "\n";
    std::cout << "  " << VERDE << "[✓] Profesional  : " << BLANCO << "Dr/a. " << med->getApellido() << ", " << med->getNombre()
              << GRIS << " (" << med->getMatricula() << ")" << RESET << "\n\n";

    std::cout << "  " << BG_HEADER << " PASO 4/5 " << RESET << " " << BLANCO << NEGRITA
              << "Defina fecha y horario de la consulta" << RESET << "\n\n";

    std::string fecha, hora;
    bool errFH = false;
    while (true) {
        fecha = leerFecha("  ▸ Fecha del turno", true);
        if (fecha == "0") {
            imprimirMensajeAviso("Reserva de turno cancelada.");
            pausar();
            return;
        }

        hora = leerHora("  ▸ Hora del turno", true);
        if (hora == "0") {
            imprimirMensajeAviso("Reserva de turno cancelada.");
            pausar();
            return;
        }

        if (!esFechaHoraNoPasada(fecha, hora)) {
            mostrarErrorBucle("[✕] FECHA U HORA PASADA (hoy es " + obtenerFechaActualStr() + " " + obtenerHoraActualStr() + " hs). Elija horario futuro.", errFH, 2);
        } else if (servicio.estaMedicoOcupado(idMed, fecha, hora)) {
            mostrarErrorBucle("[✕] HORARIO OCUPADO: Dr/a. " + med->getApellido() + " ya tiene turno el " + fecha + " a las " + hora + ".", errFH, 2);
        } else if (servicio.estaPacienteOcupado(idPac, fecha, hora)) {
            mostrarErrorBucle("[✕] CONFLICTO: " + pac->getApellido() + " ya tiene turno el " + fecha + " a las " + hora + ".", errFH, 2);
        } else {
            std::cout << "  " << VERDE << "[✓] Horario verificado y disponible para profesional y paciente.\n" << RESET;
            break;
        }
    }

    // Paso 5: motivo de la consulta y confirmacion final
    std::cout << "\n  " << BG_HEADER << " PASO 5/5 " << RESET << " " << BLANCO << NEGRITA
              << "Ingrese el motivo de la consulta y confirme" << RESET << "\n\n";

    std::string motivo = leerMotivoConsulta("  ▸ Motivo de consulta (ej: Control cardiologico anual, o 0/ESC cancela): ", true);
    if (motivo == "0") {
        imprimirMensajeAviso("Reserva de turno cancelada.");
        pausar();
        return;
    }

    // Muestra el resumen antes de guardar el turno
    std::cout << "\n  " << CIAN << "┌" << repetir("─", ANCHO_PANEL) << "┐" << RESET << "\n";
    imprimirLineaCaja(AMARILLO + NEGRITA + "RESUMEN DEL TURNO A CONFIRMAR" + RESET, CIAN);
    std::cout << "  " << CIAN << "├" << repetir("─", ANCHO_PANEL) << "┤" << RESET << "\n";
    imprimirLineaCaja(GRIS + "Paciente     : " + RESET + BLANCO + pac->getApellido() + ", " + pac->getNombre() + " (DNI " + pac->getDni() + ")" + RESET, CIAN);
    imprimirLineaCaja(GRIS + "Especialidad : " + RESET + AZUL + NEGRITA + med->getEspecialidad() + RESET, CIAN);
    imprimirLineaCaja(GRIS + "Profesional  : " + RESET + BLANCO + "Dr/a. " + med->getApellido() + ", " + med->getNombre() + " (" + med->getMatricula() + ")" + RESET, CIAN);
    imprimirLineaCaja(GRIS + "Fecha y Hora : " + RESET + VERDE + fecha + " a las " + hora + " hs" + RESET, CIAN);
    imprimirLineaCaja(GRIS + "Motivo       : " + RESET + motivo, CIAN);
    std::cout << "  " << CIAN << "└" << repetir("─", ANCHO_PANEL) << "┘" << RESET << "\n\n";

    if (!confirmarAccion("  ¿Confirma registrar este turno en la agenda?")) {
        imprimirMensajeAviso("Reserva de turno descartada por el operador.");
        pausar();
        return;
    }

    try {
        int idGenerado = servicio.asignarTurno(idMed, idPac, fecha, hora, motivo);
        imprimirMensajeExito("Turno #" + std::to_string(idGenerado) + " (" + med->getEspecialidad() + ") asignado exitosamente.");

        if (confirmarAccion("\n  ¿Desea visualizar el comprobante oficial del turno ahora?")) {
            servicio.imprimirTicket(idGenerado);
        }
    } catch (const ClinicaException& e) {
        imprimirMensajeError(e.what());
    }

    pausar();
}

void InterfazUI::vistaCancelarTurno() {
    imprimirBanner("CANCELACION DE TURNO");
    mostrarTablaTurnos("AGENDA DE TURNOS REGISTRADOS");
    std::cout << "\n";
    imprimirBarraAtajos("Ingrese el ID del turno a cancelar  •  [0] o [ESC] para volver atras");

    int idTurno = 0;
    Turno* t = nullptr;
    bool errId = false;
    while (true) {
        idTurno = leerEntero("  ▸ ID del turno (o 0/ESC para volver): ", 0, 99999);
        if (idTurno == 0) return;

        t = servicio.buscarTurnoPorId(idTurno);
        if (!t) {
            mostrarErrorBucle("[✕] No existe ningun turno con el ID " + std::to_string(idTurno) + ".", errId);
        } else {
            break;
        }
    }

    std::cout << "\n  " << BLANCO << "Turno seleccionado: " << RESET << *t << "\n";

    if (t->getEstado() == "CANCELADO") {
        imprimirMensajeAviso("El turno #" + std::to_string(idTurno) + " ya se encuentra CANCELADO.");
        pausar();
        return;
    }

    if (t->getEstado() == "ATENDIDO") {
        imprimirMensajeAviso("El turno #" + std::to_string(idTurno) + " ya figura como ATENDIDO. No puede cancelarse.");
        pausar();
        return;
    }

    if (confirmarAccion("\n  ¿Confirma la cancelacion definitiva del turno #" + std::to_string(idTurno) + "?")) {
        try {
            servicio.cancelarTurno(idTurno);
            imprimirMensajeExito("Turno #" + std::to_string(idTurno) + " cancelado. El horario quedo liberado.");
        } catch (const ClinicaException& e) {
            imprimirMensajeError(e.what());
        }
    } else {
        imprimirMensajeAviso("Operacion cancelada.");
    }

    pausar();
}

void InterfazUI::vistaReprogramarTurno() {
    imprimirBanner("REPROGRAMACION DE TURNO");
    mostrarTablaTurnos("AGENDA DE TURNOS REGISTRADOS");
    std::cout << "\n";
    imprimirBarraAtajos("Ingrese el ID del turno a reprogramar  •  [0] o [ESC] para volver atras");

    int idTurno = 0;
    Turno* t = nullptr;
    bool errId = false;
    while (true) {
        idTurno = leerEntero("  ▸ ID del turno (o 0/ESC para volver): ", 0, 99999);
        if (idTurno == 0) return;

        t = servicio.buscarTurnoPorId(idTurno);
        if (!t) {
            mostrarErrorBucle("[✕] No existe ningun turno con el ID " + std::to_string(idTurno) + ".", errId);
        } else {
            break;
        }
    }

    std::cout << "\n  " << BLANCO << "Turno actual: " << RESET << *t << "\n\n";

    if (t->getEstado() == "CANCELADO") {
        imprimirMensajeAviso("No es posible reprogramar un turno cancelado. Asigne uno nuevo desde la agenda.");
        pausar();
        return;
    }

    if (t->getEstado() == "ATENDIDO") {
        imprimirMensajeAviso("El turno ya fue ATENDIDO. No corresponde reprogramarlo.");
        pausar();
        return;
    }

    Medico* medT = servicio.buscarMedicoPorId(t->getIdMedico());
    Paciente* pacT = servicio.buscarPacientePorId(t->getIdPaciente());
    if (!medT || !medT->isActivo() || !pacT || !pacT->isActivo()) {
        imprimirMensajeError("No se puede reprogramar porque el medico o el paciente asociado esta dado de baja.");
        pausar();
        return;
    }

    std::string nuevaFecha, nuevaHora;
    bool errFH = false;
    while (true) {
        nuevaFecha = leerFecha("  ▸ Nueva fecha", true);
        if (nuevaFecha == "0") { imprimirMensajeAviso("Reprogramacion cancelada."); pausar(); return; }

        nuevaHora = leerHora("  ▸ Nueva hora", true);
        if (nuevaHora == "0") { imprimirMensajeAviso("Reprogramacion cancelada."); pausar(); return; }

        if (!esFechaHoraNoPasada(nuevaFecha, nuevaHora)) {
            mostrarErrorBucle("[✕] FECHA U HORA PASADA (hoy es " + obtenerFechaActualStr() + " " + obtenerHoraActualStr() + " hs).", errFH, 2);
        } else if (nuevaFecha == t->getFecha() && nuevaHora == t->getHora()) {
            mostrarErrorBucle("[✕] Eligio la misma fecha y hora actual del turno. Ingrese otro horario.", errFH, 2);
        } else if (servicio.estaMedicoOcupado(t->getIdMedico(), nuevaFecha, nuevaHora, idTurno)) {
            mostrarErrorBucle("[✕] HORARIO OCUPADO: El medico ya tiene turno el " + nuevaFecha + " a las " + nuevaHora + ".", errFH, 2);
        } else if (servicio.estaPacienteOcupado(t->getIdPaciente(), nuevaFecha, nuevaHora, idTurno)) {
            mostrarErrorBucle("[✕] CONFLICTO: El paciente ya posee otro turno en ese horario.", errFH, 2);
        } else {
            std::cout << "  " << VERDE << "[✓] Nuevo horario disponible.\n" << RESET;
            break;
        }
    }

    try {
        servicio.reprogramarTurno(idTurno, nuevaFecha, nuevaHora);
        imprimirMensajeExito("Turno #" + std::to_string(idTurno) + " reprogramado para el " + nuevaFecha + " a las " + nuevaHora + " hs.");
    } catch (const ClinicaException& e) {
        imprimirMensajeError(e.what());
    }

    pausar();
}

void InterfazUI::vistaCambiarEstadoTurno() {
    imprimirBanner("ACTUALIZACION DE ESTADO DE TURNO");
    mostrarTablaTurnos("AGENDA DE TURNOS REGISTRADOS");
    std::cout << "\n";
    imprimirBarraAtajos("Ingrese el ID del turno a actualizar  •  [0] o [ESC] para volver atras");

    int idTurno = 0;
    Turno* t = nullptr;
    bool errId = false;
    while (true) {
        idTurno = leerEntero("  ▸ ID del turno (o 0/ESC para volver): ", 0, 99999);
        if (idTurno == 0) return;

        t = servicio.buscarTurnoPorId(idTurno);
        if (!t) {
            mostrarErrorBucle("[✕] No existe ningun turno con el ID " + std::to_string(idTurno) + ".", errId);
        } else {
            break;
        }
    }

    std::cout << "\n  " << BLANCO << "Turno actual: " << RESET << *t << "\n\n";
    if (t->getEstado() == "ATENDIDO") {
        imprimirMensajeAviso("El turno ya fue ATENDIDO y su estado es definitivo.");
        pausar();
        return;
    }
    if (t->getEstado() == "CANCELADO") {
        imprimirMensajeAviso("El turno esta CANCELADO y no puede reactivarse para evitar choques de agenda. Asigne un nuevo turno.");
        pausar();
        return;
    }

    std::cout << "  " << TURQUESA << "┌" << repetir("─", ANCHO_PANEL) << "┐" << RESET << "\n";
    imprimirOpcionMenu("1", "PENDIENTE", "Consulta programada a la espera de atencion", AMARILLO);
    imprimirOpcionMenu("2", "ATENDIDO", "Consulta medica efectuada correctamente", VERDE);
    imprimirOpcionMenu("3", "CANCELADO", "Turno anulado (libera el horario)", ROJO);
    imprimirOpcionMenu("0", "Volver atras", "No realizar cambios", GRIS);
    std::cout << "  " << TURQUESA << "└" << repetir("─", ANCHO_PANEL) << "┘" << RESET << "\n\n";

    int opc = leerEntero("  ▸ Nuevo estado [0-3]: ", 0, 3);
    if (opc == 0) return;

    std::string nuevoEst = (opc == 1 ? "PENDIENTE" : (opc == 2 ? "ATENDIDO" : "CANCELADO"));
    if (t->getEstado() == nuevoEst) {
        imprimirMensajeAviso("El turno ya se encontraba en estado " + nuevoEst + ". No hubo cambios.");
        pausar();
        return;
    }

    try {
        servicio.cambiarEstadoTurno(idTurno, nuevoEst);
        imprimirMensajeExito("Estado del turno #" + std::to_string(idTurno) + " actualizado a " + nuevoEst + ".");
    } catch (const ClinicaException& e) {
        imprimirMensajeError(e.what());
    }

    pausar();
}

void InterfazUI::vistaListarTurnos() {
    imprimirBanner("AGENDA CRONOLOGICA COMPLETA");
    mostrarTablaTurnos("TURNOS INDEXADOS EN ARBOL BINARIO (INORDEN)");
    pausar();
}

void InterfazUI::vistaBuscarTurno() {
    imprimirBanner("CONSULTA DETALLADA DE TURNO");
    mostrarTablaTurnos("AGENDA DISPONIBLE");
    std::cout << "\n";
    imprimirBarraAtajos("Ingrese el ID del turno a consultar  •  [0] o [ESC] para volver atras");

    int idTurno = 0;
    Turno* t = nullptr;
    bool errId = false;
    while (true) {
        idTurno = leerEntero("  ▸ ID de Turno (o 0/ESC para volver): ", 0, 99999);
        if (idTurno == 0) return;

        t = servicio.buscarTurnoPorId(idTurno);
        if (!t) {
            mostrarErrorBucle("[✕] No existe ningun turno con el ID " + std::to_string(idTurno) + ".", errId);
        } else {
            break;
        }
    }

    try {
        servicio.imprimirTicket(idTurno);
    } catch (const ClinicaException& e) {
        imprimirMensajeError(e.what());
    }

    pausar();
}

void InterfazUI::vistaImprimirComprobante() {
    imprimirBanner("EMISION DE COMPROBANTE OFICIAL");
    mostrarTablaTurnos("AGENDA DE TURNOS REGISTRADOS");
    std::cout << "\n";
    imprimirBarraAtajos("Ingrese el ID del turno para generar su comprobante  •  [0] o [ESC] para volver");

    int idTurno = 0;
    Turno* t = nullptr;
    bool errId = false;
    while (true) {
        idTurno = leerEntero("  ▸ ID de Turno (o 0/ESC para volver): ", 0, 99999);
        if (idTurno == 0) return;

        t = servicio.buscarTurnoPorId(idTurno);
        if (!t) {
            mostrarErrorBucle("[✕] No existe ningun turno con el ID " + std::to_string(idTurno) + ".", errId);
        } else {
            break;
        }
    }

    try {
        servicio.imprimirTicket(idTurno);
    } catch (const ClinicaException& e) {
        imprimirMensajeError(e.what());
    }

    pausar();
}

void InterfazUI::vistaVisualizarArbol() {
    imprimirBanner("ESTRUCTURA DEL ARBOL BINARIO (ABB)");
    std::cout << "  " << BLANCO << "Indice cronologico de turnos almacenado en memoria y persistido en "
              << CIAN << "data/arbol_turnos.dat" << RESET << "\n";
    std::cout << "  " << GRIS << "Leyenda: ◉ Raiz  •  ┌── Rama derecha (posterior)  •  └── Rama izquierda (anterior)\n\n" << RESET;

    servicio.mostrarEstructuraArbol();

    std::cout << "\n  " << TURQUESA << "┌" << repetir("─", ANCHO_PANEL) << "┐" << RESET << "\n";
    imprimirLineaCaja(CIAN + "Altura maxima calculada recursivamente: " + BLANCO +
                      std::to_string(servicio.getAlturaArbol()) + " niveles" + RESET);
    std::cout << "  " << TURQUESA << "└" << repetir("─", ANCHO_PANEL) << "┘" << RESET << "\n";
    pausar();
}

// =========================================================================
// OPCIONAL 4 - REPORTES Y ESTADISTICAS (Agenda por fecha, medico, paciente)
// =========================================================================
// Seccion de reportes y estadisticas

void InterfazUI::menuReportes() {
    int opc = -1;
    do {
        imprimirBanner("REPORTES Y ESTADISTICAS CLINICAS");

        std::cout << "  " << TURQUESA << "┌" << repetir("─", ANCHO_PANEL) << "┐" << RESET << "\n";
        imprimirLineaCaja(CIAN + NEGRITA + "INFORMES OPERATIVOS Y METRICAS" + RESET);
        std::cout << "  " << TURQUESA << "├" << repetir("─", ANCHO_PANEL) << "┤" << RESET << "\n";
        imprimirOpcionMenu("1", "Agenda por fecha", "Consultar turnos de un dia y exportar a archivo");
        imprimirOpcionMenu("2", "Agenda por medico", "Ver cronograma completo de un profesional especifico");
        imprimirOpcionMenu("3", "Historial por paciente", "Consultar antecedentes de consultas de un paciente");
        imprimirOpcionMenu("4", "Tablero de estadisticas", "Metricas visuales, tasas y demanda por especialidad");
        std::cout << "  " << TURQUESA << "├" << repetir("─", ANCHO_PANEL) << "┤" << RESET << "\n";
        imprimirOpcionMenu("0", "Volver al panel principal", "Regresar al menu principal", ROJO);
        std::cout << "  " << TURQUESA << "└" << repetir("─", ANCHO_PANEL) << "┘" << RESET << "\n\n";

        imprimirBarraAtajos();
        opc = leerEntero("  " + CIAN + "▸ " + BLANCO + "Seleccione una opcion [0-4]: " + RESET, 0, 4);

        switch (opc) {
            case 1: vistaReportePorFecha(); break;
            case 2: vistaReportePorMedico(); break;
            case 3: vistaReportePorPaciente(); break;
            case 4: vistaEstadisticas(); break;
        }
    } while (opc != 0);
}

void InterfazUI::vistaReportePorFecha() {
    imprimirBanner("REPORTE DE AGENDA POR FECHA");
    imprimirBarraAtajos("Ingrese una fecha valida en formato DD/MM/AAAA  •  [0] o [ESC] para volver");

    std::string fecha = leerFecha("  ▸ Fecha a consultar", true);
    if (fecha == "0") return;

    auto lista = servicio.filtrarTurnosPorFecha(fecha);
    std::stringstream buffer;
    buffer << "CLINICA CENTRAL - REPORTE DE TURNOS DEL DIA " << fecha << "\n";
    buffer << "=======================================================================\n\n";

    if (lista.empty()) {
        imprimirMensajeAviso("No hay turnos programados para el dia " + fecha + ".");
    } else {
        std::cout << "\n  " << CIAN << NEGRITA << "Turnos registrados para el " << fecha << " (" << lista.size() << "):" << RESET << "\n\n";
        for (const auto& t : lista) {
            Medico* m = servicio.buscarMedicoPorId(t.getIdMedico());
            Paciente* p = servicio.buscarPacientePorId(t.getIdPaciente());
            std::string linea = "  • " + t.getHora() + " hs  |  " +
                                (m ? m->getEspecialidad() + " - Dr. " + m->getApellido() : "Medico ?") +
                                "  |  Paciente: " + (p ? p->getApellido() + ", " + p->getNombre() : "?") +
                                "  |  [" + t.getEstado() + "]  |  " + t.getMotivo();
            std::cout << "  " << linea << "\n";
            buffer << linea << "\n";
        }

        if (confirmarAccion("\n  ¿Desea exportar este reporte a un archivo de texto en data/?")) {
            std::string nom = "reporte_fecha_" + fecha.substr(0, 2) + "_" + fecha.substr(3, 2) + "_" + fecha.substr(6, 4) + ".txt";
            try {
                servicio.exportarReporteTexto(nom, buffer.str());
                imprimirMensajeExito("Reporte exportado correctamente en data/" + nom);
            } catch (const ClinicaException& e) {
                imprimirMensajeError(e.what());
            }
        }
    }

    pausar();
}

void InterfazUI::vistaReportePorMedico() {
    imprimirBanner("REPORTE DE AGENDA POR PROFESIONAL");
    mostrarTablaMedicos("STAFF MEDICO REGISTRADO");
    std::cout << "\n";
    imprimirBarraAtajos("Ingrese el ID del profesional  •  [0] o [ESC] para volver atras");

    int idMed = 0;
    Medico* m = nullptr;
    bool errId = false;
    while (true) {
        idMed = leerEntero("  ▸ ID del Medico (o 0/ESC para volver): ", 0, 99999);
        if (idMed == 0) return;

        m = servicio.buscarMedicoPorId(idMed);
        if (!m) {
            mostrarErrorBucle("[✕] No existe ningun medico con el ID " + std::to_string(idMed) + ".", errId);
        } else {
            break;
        }
    }

    std::stringstream buffer;
    buffer << "CLINICA CENTRAL - AGENDA DE DR/A. " << m->getApellido() << ", " << m->getNombre()
           << " (" << m->getEspecialidad() << " - " << m->getMatricula() << ")\n";
    buffer << "=======================================================================\n\n";

    auto lista = servicio.filtrarTurnosPorMedico(idMed);
    if (lista.empty()) {
        imprimirMensajeAviso("Dr/a. " + m->getApellido() + " no posee turnos registrados en la agenda.");
    } else {
        std::cout << "\n  " << CIAN << NEGRITA << "Turnos de Dr/a. " << m->getApellido()
                  << " (" << m->getEspecialidad() << "):" << RESET << "\n\n";
        for (const auto& t : lista) {
            Paciente* p = servicio.buscarPacientePorId(t.getIdPaciente());
            std::string linea = "  • Turno #" + std::to_string(t.getIdTurno()) + "  |  " +
                                t.getFecha() + " " + t.getHora() + " hs  |  Paciente: " +
                                (p ? p->getApellido() + ", " + p->getNombre() + " (DNI " + p->getDni() + ")" : "?") +
                                "  |  [" + t.getEstado() + "]  |  " + t.getMotivo();
            std::cout << "  " << linea << "\n";
            buffer << linea << "\n";
        }

        if (confirmarAccion("\n  ¿Desea exportar esta agenda a un archivo en data/?")) {
            std::string nom = "reporte_medico_" + std::to_string(idMed) + ".txt";
            try {
                servicio.exportarReporteTexto(nom, buffer.str());
                imprimirMensajeExito("Reporte exportado correctamente en data/" + nom);
            } catch (const ClinicaException& e) {
                imprimirMensajeError(e.what());
            }
        }
    }

    pausar();
}

void InterfazUI::vistaReportePorPaciente() {
    imprimirBanner("HISTORIAL DE CONSULTAS POR PACIENTE");
    mostrarTablaPacientes("PADRON DE PACIENTES");
    std::cout << "\n";
    imprimirBarraAtajos("Ingrese el ID del paciente  •  [0] o [ESC] para volver atras");

    int idPac = 0;
    Paciente* p = nullptr;
    bool errId = false;
    while (true) {
        idPac = leerEntero("  ▸ ID del Paciente (o 0/ESC para volver): ", 0, 99999);
        if (idPac == 0) return;

        p = servicio.buscarPacientePorId(idPac);
        if (!p) {
            mostrarErrorBucle("[✕] No existe ningun paciente con el ID " + std::to_string(idPac) + ".", errId);
        } else {
            break;
        }
    }

    std::stringstream buffer;
    buffer << "CLINICA CENTRAL - HISTORIAL DE TURNOS DE " << p->getApellido() << ", " << p->getNombre()
           << " (DNI " << p->getDni() << " - " << p->getObraSocial() << ")\n";
    buffer << "=======================================================================\n\n";

    auto lista = servicio.filtrarTurnosPorPaciente(idPac);
    if (lista.empty()) {
        imprimirMensajeAviso("El paciente " + p->getApellido() + ", " + p->getNombre() + " no posee turnos registrados.");
    } else {
        std::cout << "\n  " << CIAN << NEGRITA << "Historial de " << p->getApellido() << ", " << p->getNombre() << ":" << RESET << "\n\n";
        for (const auto& t : lista) {
            Medico* m = servicio.buscarMedicoPorId(t.getIdMedico());
            std::string linea = "  • Turno #" + std::to_string(t.getIdTurno()) + "  |  " +
                                t.getFecha() + " " + t.getHora() + " hs  |  " +
                                (m ? m->getEspecialidad() + " - Dr/a. " + m->getApellido() : "?") +
                                "  |  [" + t.getEstado() + "]  |  " + t.getMotivo();
            std::cout << "  " << linea << "\n";
            buffer << linea << "\n";
        }

        if (confirmarAccion("\n  ¿Desea exportar este historial a un archivo en data/?")) {
            std::string nom = "reporte_paciente_" + std::to_string(idPac) + ".txt";
            try {
                servicio.exportarReporteTexto(nom, buffer.str());
                imprimirMensajeExito("Historial exportado correctamente en data/" + nom);
            } catch (const ClinicaException& e) {
                imprimirMensajeError(e.what());
            }
        }
    }

    pausar();
}

void InterfazUI::vistaEstadisticas() {
    imprimirBanner("TABLERO DE ESTADISTICAS GENERALES");

    int totalTurnos = 0, pendientes = 0, atendidos = 0, cancelados = 0;
    servicio.obtenerEstadisticas(totalTurnos, pendientes, atendidos, cancelados);

    int totalMedicos = static_cast<int>(servicio.getMedicos().size());
    int medicosActivos = 0;
    for (const auto& m : servicio.getMedicos()) if (m.isActivo()) medicosActivos++;

    int totalPacientes = static_cast<int>(servicio.getPacientes().size());
    int pacientesActivos = 0;
    for (const auto& p : servicio.getPacientes()) if (p.isActivo()) pacientesActivos++;

    std::cout << "  " << TURQUESA << "┌" << repetir("─", ANCHO_PANEL) << "┐" << RESET << "\n";
    imprimirLineaCaja(CIAN + NEGRITA + "RESUMEN OPERATIVO DEL CONSULTORIO" + RESET);
    std::cout << "  " << TURQUESA << "├" << repetir("─", ANCHO_PANEL) << "┤" << RESET << "\n";
    imprimirLineaCaja(GRIS + "Staff medico registrado       : " + RESET + BLANCO + std::to_string(totalMedicos) +
                      " totales  (" + VERDE + std::to_string(medicosActivos) + " activos" + RESET + ", " +
                      ROJO + std::to_string(totalMedicos - medicosActivos) + " baja logica" + RESET + ")");
    imprimirLineaCaja(GRIS + "Padron de pacientes           : " + RESET + BLANCO + std::to_string(totalPacientes) +
                      " totales  (" + VERDE + std::to_string(pacientesActivos) + " activos" + RESET + ", " +
                      ROJO + std::to_string(totalPacientes - pacientesActivos) + " baja logica" + RESET + ")");
    imprimirLineaCaja(GRIS + "Turnos registrados (historico): " + RESET + BLANCO + std::to_string(totalTurnos) +
                      " turnos  •  Altura del Arbol ABB: " + CIAN + std::to_string(servicio.getAlturaArbol()) + " niveles" + RESET);
    imprimirLineaCaja(GRIS + "Instancias Persona en memoria : " + RESET + AZUL + std::to_string(Persona::getTotalPersonas()) +
                      GRIS + " (contador estatico de POO)" + RESET);
    std::cout << "  " << TURQUESA << "└" << repetir("─", ANCHO_PANEL) << "┘" << RESET << "\n\n";

    std::cout << "  " << AMARILLO << NEGRITA << "▸ DISTRIBUCION DE TURNOS POR ESTADO" << RESET << "\n\n";
    imprimirBarraProgreso("Pendientes de atencion", pendientes, totalTurnos, AMARILLO);
    imprimirBarraProgreso("Atendidos efectivamente", atendidos, totalTurnos, VERDE);
    imprimirBarraProgreso("Cancelados", cancelados, totalTurnos, ROJO);

    auto porEsp = servicio.obtenerTurnosPorEspecialidad();
    if (!porEsp.empty()) {
        std::cout << "\n  " << AMARILLO << NEGRITA << "▸ DEMANDA POR ESPECIALIDAD MEDICA" << RESET << "\n\n";
        for (const auto& par : porEsp) {
            imprimirBarraProgreso(par.first, par.second, totalTurnos, CIAN);
        }
    }

    pausar();
}
