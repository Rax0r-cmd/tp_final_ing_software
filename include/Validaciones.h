#ifndef VALIDACIONES_H
#define VALIDACIONES_H

#include <string>

// Modulo de validacion profunda y captura blindada de datos por consola.
// Implementa doble capa de proteccion:
//   Capa 1 (Entrada): Filtrado de teclas por tipo de campo, bloqueo de pegado/arrastre
//                     de archivos o imagenes (Ctrl+V, Shift+Insert, rafagas) y tecla ESC.
//   Capa 2 (Semantica): Validacion estricta de formato, longitud, rangos, fechas reales,
//                       patrones de rutas/imagenes y proteccion contra inyeccion de delimitadores.
namespace Validaciones {

    // Enumeracion de perfiles de entrada permitidos por campo
    enum class TipoEntrada {
        SOLO_DIGITOS,
        SOLO_LETRAS,
        ESPECIALIDAD,
        TELEFONO,
        MATRICULA,
        OBRA_SOCIAL,
        AFILIADO,
        FECHA,
        HORA,
        MOTIVO,
        USUARIO,
        PASSWORD,
        CONFIRMACION
    };

    // Lectores interactivos de alto nivel (con validacion en tiempo real y opcion de cancelar con 0 o ESC)
    int leerEntero(const std::string& mensaje, int min, int max, bool permitirEscComoCero = true);
    std::string leerNombreOApellido(const std::string& mensaje, bool permitirCancelar = false);
    std::string leerEspecialidad(const std::string& mensaje, bool permitirCancelar = false);
    std::string leerObraSocial(const std::string& mensaje, bool permitirCancelar = false);
    std::string leerNumeroAfiliado(const std::string& mensaje, bool permitirCancelar = false);
    std::string leerMotivoConsulta(const std::string& mensaje, bool permitirCancelar = false);
    std::string leerDNI(const std::string& mensaje, bool permitirCancelar = false);
    std::string leerTelefono(const std::string& mensaje, bool permitirCancelar = false);
    std::string leerMatricula(const std::string& mensaje, bool permitirCancelar = false);
    std::string leerFecha(const std::string& mensaje, bool permitirCancelar = false);
    std::string leerHora(const std::string& mensaje, bool permitirCancelar = false);
    std::string leerUsuario(const std::string& mensaje, bool permitirCancelar = false);
    std::string leerContrasena(const std::string& mensaje, bool permitirCancelar = false);
    bool confirmarAccion(const std::string& mensaje);

    // Validadores semanticos puros (Capa 2 - reutilizados por UI y ClinicaServicio)
    bool esCadenaSegura(const std::string& texto, size_t maxLen);
    bool contienePatronImagenORuta(const std::string& texto);
    bool esNombreValido(const std::string& texto);
    bool esEspecialidadValida(const std::string& texto);
    bool esObraSocialValida(const std::string& texto);
    bool esNumeroAfiliadoValido(const std::string& texto);
    bool esMotivoValido(const std::string& texto);
    bool esDniValido(const std::string& dni);
    bool esTelefonoValido(const std::string& entrada, std::string& digitosLimpios);
    bool esMatriculaValida(const std::string& entrada, std::string& matriculaNormalizada);
    bool esFechaCadenaValida(const std::string& entrada);
    bool esHoraCadenaValida(const std::string& entrada);
    bool esUsuarioValido(const std::string& texto);
    bool esContrasenaValida(const std::string& texto);
    bool esBisiesto(int anio);
    bool esFechaValida(int dia, int mes, int anio);

    // Utilidades de consola y normalizacion
    std::string normalizarEspacios(const std::string& texto);
    std::string aMayusculasAscii(const std::string& texto);
    std::string aMinusculasAscii(const std::string& texto);
    std::string obtenerFechaActualStr();
    std::string obtenerHoraActualStr();
    void pausar();
    void limpiarPantalla();
}

#endif // VALIDACIONES_H
