#ifndef VALIDACIONES_H
#define VALIDACIONES_H

#include <string>

// =========================================================================
// PUNTO 8 - VALIDACION DE ENTRADAS (Doble capa: tecla a tecla + reglas)
// =========================================================================
// Funciones para pedir datos por teclado y revisar que esten bien escritos
// Asi evitamos que el programa se rompa si ponen letras en vez de numeros, simbolos raros o pegan cosas
namespace Validaciones {

    // Tipos de campos para saber que teclas dejar pasar en cada uno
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

    // Funciones que piden cada dato en pantalla (dejan cancelar con 0 o ESC)
    int leerEntero(const std::string& mensaje, int min, int max, bool permitirEscComoCero = true);
    std::string leerNombreOApellido(const std::string& mensaje, bool permitirCancelar = false);
    std::string leerEspecialidad(const std::string& mensaje, bool permitirCancelar = false);
    std::string leerObraSocial(const std::string& mensaje, bool permitirCancelar = false);
    std::string leerNumeroAfiliado(const std::string& mensaje, bool permitirCancelar = false);
    std::string leerMotivoConsulta(const std::string& mensaje, bool permitirCancelar = false);
    std::string leerDNI(const std::string& mensaje, bool permitirCancelar = false);
    int leerEdad(const std::string& mensaje, int minEdad, int maxEdad, bool permitirCancelar = false);
    std::string leerTelefono(const std::string& mensaje, bool permitirCancelar = false);
    std::string leerMatricula(const std::string& mensaje, bool permitirCancelar = false);
    std::string leerFecha(const std::string& mensaje, bool permitirCancelar = false);
    std::string leerHora(const std::string& mensaje, bool permitirCancelar = false);
    std::string leerUsuario(const std::string& mensaje, bool permitirCancelar = false);
    std::string leerContrasena(const std::string& mensaje, bool permitirCancelar = false);
    bool confirmarAccion(const std::string& mensaje);

    // Funciones que devuelven true o false para chequear si un dato es valido
    bool esCadenaSegura(const std::string& texto, size_t maxLen);
    bool contienePatronImagenORuta(const std::string& texto);
    bool esNombreValido(const std::string& texto);
    bool esEspecialidadValida(const std::string& texto);
    bool esObraSocialValida(const std::string& texto);
    bool esNumeroAfiliadoValido(const std::string& texto);
    bool esMotivoValido(const std::string& texto);
    bool esDniValido(const std::string& dni);
    bool esEdadValida(int edad, int minEdad = 1, int maxEdad = 105);
    bool esTelefonoValido(const std::string& entrada, std::string& digitosLimpios);
    bool esMatriculaValida(const std::string& entrada, std::string& matriculaNormalizada);
    bool esFechaCadenaValida(const std::string& entrada);
    bool esHoraCadenaValida(const std::string& entrada);
    bool esUsuarioValido(const std::string& texto);
    bool esContrasenaValida(const std::string& texto);
    bool esBisiesto(int anio);
    bool esFechaValida(int dia, int mes, int anio);
    bool esFechaNoPasada(const std::string& fecha);
    bool esFechaHoraNoPasada(const std::string& fecha, const std::string& hora);

    // Ayudas varias para acomodar texto, sacar fecha/hora y limpiar la pantalla
    std::string normalizarEspacios(const std::string& texto);
    std::string aMayusculasAscii(const std::string& texto);
    std::string aMinusculasAscii(const std::string& texto);
    std::string obtenerFechaActualStr();
    std::string obtenerHoraActualStr();
    void mostrarErrorBucle(const std::string& mensajeError, bool& huboError, int lineasPrompt = 1);
    void pausar();
    void limpiarPantalla();
}

#endif // VALIDACIONES_H
