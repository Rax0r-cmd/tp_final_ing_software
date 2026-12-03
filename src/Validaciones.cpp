#include "../include/Validaciones.h"
#include "../include/Colores.h"
#include "../include/Excepciones.h"
#include <iostream>
#include <cctype>
#include <sstream>
#include <cstdlib>
#include <vector>
#include <ctime>
#include <iomanip>

#if defined(_WIN32) || defined(_WIN64)
#include <conio.h>
#include <io.h>
#include <cstdio>
#else
#include <unistd.h>
#endif

namespace Validaciones {

// Struct chiquito para devolver lo que escribio, si toco ESC y si quedo un aviso arriba
struct CapturaConsola {
    std::string texto;
    bool canceladoEsc;
    int lineasExtra;
};

static bool esConsolaInteractiva() {
#if defined(_WIN32) || defined(_WIN64)
    return (_isatty(_fileno(stdin)) != 0 && _isatty(_fileno(stdout)) != 0);
#else
    return (isatty(fileno(stdin)) != 0 && isatty(fileno(stdout)) != 0);
#endif
}

static int contarSaltosLinea(const std::string& texto) {
    int n = 0;
    for (size_t i = 0; i < texto.size(); ++i) {
        if (texto[i] == '\n') n++;
    }
    return n;
}

// Muestra el aviso de pegado un momento en el mismo lugar y luego lo borra para seguir escribiendo limpio
static void mostrarAvisoPegadoEnSitio(const std::string& mensaje, const std::string& textoVisible,
                                      const std::string& aviso, bool& avisoMostrado) {
    avisoMostrado = false;
    if (esConsolaInteractiva()) {
        int subir = contarSaltosLinea(mensaje);
        if (subir > 0) {
            std::cout << "\033[" << subir << "A";
        }
        std::cout << "\r\033[J";
        std::cout << "  " << Colores::AMARILLO << aviso << Colores::RESET << "\n" << std::flush;
#if defined(_WIN32) || defined(_WIN64)
        Sleep(1500);
        while (_kbhit()) _getch();
#endif
        std::cout << "\033[1A\r\033[J" << mensaje << textoVisible << std::flush;
    } else {
        std::cout << "\n  " << Colores::AMARILLO << aviso << Colores::RESET << "\n"
                  << mensaje << textoVisible << std::flush;
    }
}

// Muestra el error en rojo un momento y despues lo borra solo para volver a pedir el dato en limpio
static void mostrarErrorEnSitio(const std::string& prompt, const std::string& mensajeError,
                                bool& huboError, int lineasExtra) {
    (void)lineasExtra;
    huboError = false;
    if (esConsolaInteractiva()) {
        int subir = contarSaltosLinea(prompt) + 1;
        std::cout << "\033[" << subir << "A\r\033[J";
        std::cout << "  " << Colores::ROJO << mensajeError << Colores::RESET << "\n" << std::flush;
#if defined(_WIN32) || defined(_WIN64)
        Sleep(1500);
        while (_kbhit()) _getch();
#endif
        std::cout << "\033[1A\r\033[J" << std::flush;
    } else {
        std::cout << "  " << Colores::ROJO << mensajeError << Colores::RESET << "\n" << std::flush;
    }
}

// No queda nada pendiente por borrar porque el error ya desaparecio solo
static void limpiarAvisoAlAceptar(const std::string& prompt, const std::string& valorMostrado,
                                  bool huboError, int lineasExtra) {
    (void)prompt;
    (void)valorMostrado;
    (void)huboError;
    (void)lineasExtra;
}

// Se fija si el caracter es una letra comun (A-Z o a-z)
static bool esLetraAscii(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

// Se fija si son todos caracteres iguales, por ejemplo "00000000" o "aaaa"
static bool sonTodosIguales(const std::string& texto) {
    if (texto.length() < 2) return false;
    for (size_t i = 1; i < texto.length(); ++i) {
        if (texto[i] != texto[0]) return false;
    }
    return true;
}

// Se fija si repiten la misma letra 4 veces seguidas para evitar textos sin sentido como "aaaaa"
static bool tieneRepeticionAbusiva(const std::string& texto) {
    int seguidos = 1;
    for (size_t i = 1; i < texto.length(); ++i) {
        char anterior = static_cast<char>(std::tolower(static_cast<unsigned char>(texto[i - 1])));
        char actual   = static_cast<char>(std::tolower(static_cast<unsigned char>(texto[i])));
        if (actual == anterior) {
            seguidos++;
            if (seguidos >= 4) return true;
        } else {
            seguidos = 1;
        }
    }
    return false;
}

// Revisa tecla por tecla si dejamos escribir ese caracter segun el campo
static bool esCaracterAutorizado(char c, TipoEntrada tipo, const std::string& actual, bool permitirCancelar) {
    unsigned char uc = static_cast<unsigned char>(c);
    // No deja poner teclas raras ni el '|' porque lo usamos para separar en los txt
    if (uc < 32 || uc > 126 || c == '|') return false;

    // En campos de texto dejamos poner '0' solo si esta vacio para poder cancelar
    bool esCampoTexto = (tipo == TipoEntrada::SOLO_LETRAS || tipo == TipoEntrada::ESPECIALIDAD ||
                         tipo == TipoEntrada::OBRA_SOCIAL || tipo == TipoEntrada::MOTIVO);
    if (permitirCancelar && esCampoTexto) {
        if (actual.empty() && c == '0') return true;
        if (actual == "0") return false;
    }

    switch (tipo) {
        case TipoEntrada::SOLO_DIGITOS:
            return std::isdigit(uc) != 0;

        case TipoEntrada::SOLO_LETRAS:
            if (esLetraAscii(c)) return true;
            if (c == ' ' || c == '\'' || c == '-') {
                if (actual.empty()) return false;
                char prev = actual.back();
                if (prev == ' ' || prev == '\'' || prev == '-') return false;
                return true;
            }
            return false;

        case TipoEntrada::ESPECIALIDAD:
            if (esLetraAscii(c)) return true;
            if (c == ' ' || c == '-' || c == '/') {
                if (actual.empty()) return false;
                char prev = actual.back();
                if (prev == ' ' || prev == '-' || prev == '/') return false;
                return true;
            }
            return false;

        case TipoEntrada::TELEFONO:
            if (std::isdigit(uc)) return true;
            if (c == '+' && actual.empty()) return true;
            if (c == ' ' || c == '-' || c == '(' || c == ')') {
                if (actual.empty() && c != '(') return false;
                return true;
            }
            return false;

        case TipoEntrada::MATRICULA:
            if (esLetraAscii(c) || std::isdigit(uc)) return true;
            if (c == '-' && !actual.empty() && actual.back() != '-') return true;
            return false;

        case TipoEntrada::OBRA_SOCIAL:
            if (esLetraAscii(c)) return true;
            if (std::isdigit(uc)) return !actual.empty();
            if (c == ' ' || c == '-' || c == '.' || c == '/') {
                if (actual.empty()) return false;
                char prev = actual.back();
                if (prev == ' ' || prev == '-' || prev == '/') return false;
                return true;
            }
            return false;

        case TipoEntrada::AFILIADO:
            if (esLetraAscii(c) || std::isdigit(uc)) return true;
            if ((c == '-' || c == '/') && !actual.empty() && actual.back() != '-' && actual.back() != '/') return true;
            return false;

        case TipoEntrada::FECHA:
            // Solo deja escribir digitos porque las '/' se ponen solas
            return std::isdigit(uc) != 0;

        case TipoEntrada::HORA:
            // Solo deja escribir digitos porque el ':' se pone solo
            return std::isdigit(uc) != 0;

        case TipoEntrada::MOTIVO:
            if (esLetraAscii(c) || std::isdigit(uc)) return true;
            if (c == ' ') return !actual.empty() && actual.back() != ' ';
            if (c == ',' || c == '.' || c == '-' || c == '(' || c == ')') {
                if (actual.empty() && c != '(') return false;
                return true;
            }
            return false;

        case TipoEntrada::USUARIO:
            if (esLetraAscii(c) || std::isdigit(uc)) return true;
            if ((c == '_' || c == '.') && !actual.empty() && actual.back() != '_' && actual.back() != '.') return true;
            return false;

        case TipoEntrada::PASSWORD:
            return (uc >= 33 && uc <= 126 && c != '|');

        case TipoEntrada::CONFIRMACION:
            return (c == 'S' || c == 's' || c == 'N' || c == 'n');
    }
    return false;
}

// =========================================================================
// PUNTO 8 - VALIDACION DE ENTRADAS (Capa 1: tecla a tecla, anti-pegado, auto / y :)
// =========================================================================
// Lee lo que escribe el usuario tecla por tecla con _getch() para:
// - frenar letras o simbolos que no van en ese campo
// - bloquear Ctrl+V y que no peguen archivos o imagenes
// - tapar la contrasena con '*'
// - poder cancelar en cualquier momento tocando ESC
static CapturaConsola leerEntradaControlada(const std::string& mensaje, TipoEntrada tipo,
                                            size_t maxLen, bool permitirCancelar, bool ocultar = false) {
    std::cout << mensaje << std::flush;

#if defined(_WIN32) || defined(_WIN64)
    if (_isatty(_fileno(stdin)) != 0) {
        std::string buffer = "";
        bool avisoMostrado = false;

        while (true) {
            int tecla = _getch();

            // Si tocan flechas o teclas de funcion las ignoramos
            if (tecla == 0 || tecla == 224) {
                if (_kbhit()) _getch();
                continue;
            }

            // Si tocan Ctrl+C salimos del programa
            if (tecla == 3) {
                std::cout << "\n";
                std::exit(0);
            }

            // Si tocan Ctrl+V (codigo 22) lo bloqueamos para que no peguen cosas
            if (tecla == 22) {
                while (_kbhit()) _getch();
                mostrarAvisoPegadoEnSitio(
                    mensaje,
                    ocultar ? std::string(buffer.size(), '*') : buffer,
                    "[!] Pegado bloqueado por seguridad. Ingrese los datos por teclado.",
                    avisoMostrado
                );
                continue;
            }

            // Si tocan ESC (codigo 27) cancela y vuelve atras
            if (tecla == 27) {
                if (permitirCancelar) {
                    std::cout << " " << Colores::GRIS << "[ESC - Cancelado]" << Colores::RESET << "\n";
                    return { "0", true, avisoMostrado ? 1 : 0 };
                }
                continue;
            }

            // Enter (codigo 13) termina de escribir; si hay mas teclas en cola (pegado multilinea o Enter trabado) las vaciamos
            if (tecla == 13) {
                if (_kbhit()) {
                    while (_kbhit()) _getch();
                    mostrarAvisoPegadoEnSitio(
                        mensaje,
                        ocultar ? std::string(buffer.size(), '*') : buffer,
                        "[!] Pegado de varias lineas o rafaga de Enter bloqueado por seguridad.",
                        avisoMostrado
                    );
                    continue;
                }
                std::cout << "\n";
                return { buffer, false, avisoMostrado ? 1 : 0 };
            }

            // Backspace (codigo 8) borra el ultimo caracter; si justo esta sobre '/' o ':' automatico borra tambien el numero anterior
            if (tecla == 8) {
                if (!buffer.empty()) {
                    if ((tipo == TipoEntrada::FECHA && buffer.back() == '/') ||
                        (tipo == TipoEntrada::HORA && buffer.back() == ':')) {
                        buffer.pop_back();
                        std::cout << "\b \b";
                        if (!buffer.empty()) {
                            buffer.pop_back();
                            std::cout << "\b \b";
                        }
                        std::cout << std::flush;
                    } else {
                        buffer.pop_back();
                        std::cout << "\b \b" << std::flush;
                    }
                }
                continue;
            }

            // Si entran muchas letras juntas de golpe es porque pegaron o arrastraron un archivo, lo vaciamos
            if (_kbhit()) {
                int acumulados = 0;
                while (_kbhit()) {
                    _getch();
                    acumulados++;
                }
                if (acumulados >= 2) {
                    mostrarAvisoPegadoEnSitio(
                        mensaje,
                        ocultar ? std::string(buffer.size(), '*') : buffer,
                        "[!] Pegado masivo o arrastre de archivos/imagenes bloqueado por seguridad.",
                        avisoMostrado
                    );
                    continue;
                }
            }

            // No dejamos escribir mas del largo maximo
            if (buffer.length() >= maxLen) {
                continue;
            }

            char ch = static_cast<char>(tecla);

            // Pasamos la matricula a mayuscula sola
            if (tipo == TipoEntrada::MATRICULA && ch >= 'a' && ch <= 'z') {
                ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
            }

            // Si la tecla no corresponde a este campo la ignoramos
            if (!esCaracterAutorizado(ch, tipo, buffer, permitirCancelar)) {
                continue;
            }

            buffer += ch;
            std::cout << (ocultar ? '*' : ch) << std::flush;

            // En fecha agrega '/' sola despues del dia (2 digitos) y del mes (4 digitos)
            if (tipo == TipoEntrada::FECHA && (buffer.length() == 2 || buffer.length() == 5)) {
                buffer += '/';
                std::cout << '/' << std::flush;
            }
            // En hora agrega ':' solo despues de las horas (2 digitos)
            if (tipo == TipoEntrada::HORA && buffer.length() == 2) {
                buffer += ':';
                std::cout << ':' << std::flush;
            }
        }
    }
#endif

    // Si corremos pruebas pasando el texto por consola usamos getline comun
    std::string linea;
    if (!std::getline(std::cin, linea)) {
        throw DatoInvalidoException("Fin inesperado de la entrada de datos.");
    }
    if (!linea.empty() && linea.back() == '\r') {
        linea.pop_back();
    }
    if (linea.length() > 256) {
        linea = linea.substr(0, 256);
    }
    return { linea, false, 0 };
}

// Funciones auxiliares para acomodar texto y sacar la fecha/hora de hoy

std::string normalizarEspacios(const std::string& texto) {
    size_t inicio = texto.find_first_not_of(" \t\r\n");
    if (inicio == std::string::npos) return "";
    size_t fin = texto.find_last_not_of(" \t\r\n");
    std::string recortado = texto.substr(inicio, fin - inicio + 1);

    std::string resultado = "";
    bool espacioPrevio = false;
    for (size_t i = 0; i < recortado.length(); ++i) {
        char c = recortado[i];
        if (c == ' ' || c == '\t') {
            if (!espacioPrevio) {
                resultado += ' ';
                espacioPrevio = true;
            }
        } else {
            resultado += c;
            espacioPrevio = false;
        }
    }
    return resultado;
}

std::string aMayusculasAscii(const std::string& texto) {
    std::string res = texto;
    for (size_t i = 0; i < res.length(); ++i) {
        res[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(res[i])));
    }
    return res;
}

std::string aMinusculasAscii(const std::string& texto) {
    std::string res = texto;
    for (size_t i = 0; i < res.length(); ++i) {
        res[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(res[i])));
    }
    return res;
}

std::string obtenerFechaActualStr() {
    std::time_t ahora = std::time(nullptr);
    std::tm tmLocal{};
#if defined(_WIN32) || defined(_WIN64)
    localtime_s(&tmLocal, &ahora);
#else
    localtime_r(&ahora, &tmLocal);
#endif
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << tmLocal.tm_mday << "/"
        << std::setw(2) << (tmLocal.tm_mon + 1) << "/"
        << (tmLocal.tm_year + 1900);
    return oss.str();
}

std::string obtenerHoraActualStr() {
    std::time_t ahora = std::time(nullptr);
    std::tm tmLocal{};
#if defined(_WIN32) || defined(_WIN64)
    localtime_s(&tmLocal, &ahora);
#else
    localtime_r(&ahora, &tmLocal);
#endif
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << tmLocal.tm_hour << ":"
        << std::setw(2) << tmLocal.tm_min;
    return oss.str();
}

// =========================================================================
// PUNTO 8 - VALIDACION DE ENTRADAS (Capa 2: fechas reales, edades, DNI, horarios)
// =========================================================================
// Funciones que chequean si cada dato es valido antes de guardarlo

bool esBisiesto(int anio) {
    return (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);
}

bool esFechaValida(int dia, int mes, int anio) {
    if (anio < 2024 || anio > 2035) return false;
    if (mes < 1 || mes > 12) return false;

    int diasPorMes[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (mes == 2 && esBisiesto(anio)) {
        diasPorMes[2] = 29;
    }
    return (dia >= 1 && dia <= diasPorMes[mes]);
}

// Arma AAAAMMDD para poder comparar dos fechas facil
static std::string fechaAOrdenable(const std::string& fecha) {
    if (fecha.length() != 10) return "";
    return fecha.substr(6, 4) + fecha.substr(3, 2) + fecha.substr(0, 2);
}

// Chequea que la fecha no sea anterior al dia de hoy
bool esFechaNoPasada(const std::string& fecha) {
    if (!esFechaCadenaValida(fecha)) return false;
    return fechaAOrdenable(fecha) >= fechaAOrdenable(obtenerFechaActualStr());
}

// Chequea que la fecha y hora elegidas no hayan pasado ya respecto al reloj actual
bool esFechaHoraNoPasada(const std::string& fecha, const std::string& hora) {
    if (!esFechaCadenaValida(fecha) || !esHoraCadenaValida(hora)) return false;
    std::string fIng = fechaAOrdenable(fecha);
    std::string fHoy = fechaAOrdenable(obtenerFechaActualStr());
    if (fIng < fHoy) return false;
    if (fIng == fHoy) {
        return hora >= obtenerHoraActualStr();
    }
    return true;
}

bool contienePatronImagenORuta(const std::string& texto) {
    std::string min = aMinusculasAscii(texto);
    const std::string patrones[] = {
        ".png", ".jpg", ".jpeg", ".gif", ".bmp", ".webp", ".svg", ".ico",
        ".pdf", ".exe", ".bat", ".cmd", ".ps1", ".zip", ".rar",
        "http://", "https://", "file://", "data:image", "base64,",
        "c:\\", "d:\\", "e:\\", "\\\\", "<script"
    };
    size_t cantidad = sizeof(patrones) / sizeof(patrones[0]);
    for (size_t i = 0; i < cantidad; ++i) {
        if (min.find(patrones[i]) != std::string::npos) {
            return true;
        }
    }
    return false;
}

bool esCadenaSegura(const std::string& texto, size_t maxLen) {
    if (texto.empty() || texto.length() > maxLen) return false;
    for (size_t i = 0; i < texto.length(); ++i) {
        unsigned char c = static_cast<unsigned char>(texto[i]);
        if (c < 32 || c > 126 || c == '|') return false;
    }
    if (contienePatronImagenORuta(texto)) return false;
    return true;
}

bool esNombreValido(const std::string& texto) {
    if (!esCadenaSegura(texto, 40)) return false;
    if (!esLetraAscii(texto.front()) || !esLetraAscii(texto.back())) return false;
    if (tieneRepeticionAbusiva(texto)) return false;

    int letras = 0;
    for (size_t i = 0; i < texto.length(); ++i) {
        char c = texto[i];
        if (esLetraAscii(c)) {
            letras++;
        } else if (c == ' ' || c == '\'' || c == '-') {
            if (i > 0 && (texto[i - 1] == ' ' || texto[i - 1] == '\'' || texto[i - 1] == '-')) {
                return false;
            }
        } else {
            return false; // aca no van numeros ni simbolos
        }
    }
    return (letras >= 2);
}

bool esEspecialidadValida(const std::string& texto) {
    if (!esCadenaSegura(texto, 40)) return false;
    if (!esLetraAscii(texto.front()) || !esLetraAscii(texto.back())) return false;
    if (tieneRepeticionAbusiva(texto)) return false;

    int letras = 0;
    for (size_t i = 0; i < texto.length(); ++i) {
        char c = texto[i];
        if (esLetraAscii(c)) {
            letras++;
        } else if (c == ' ' || c == '-' || c == '/') {
            if (i > 0 && (texto[i - 1] == ' ' || texto[i - 1] == '-' || texto[i - 1] == '/')) {
                return false;
            }
        } else {
            return false;
        }
    }
    return (letras >= 3);
}

bool esObraSocialValida(const std::string& texto) {
    if (!esCadenaSegura(texto, 35)) return false;
    if (!esLetraAscii(texto.front())) return false;
    if (tieneRepeticionAbusiva(texto)) return false;

    int letras = 0;
    for (size_t i = 0; i < texto.length(); ++i) {
        char c = texto[i];
        if (esLetraAscii(c)) {
            letras++;
        } else if (std::isdigit(static_cast<unsigned char>(c))) {
            continue;
        } else if (c == ' ' || c == '-' || c == '.' || c == '/') {
            if (i > 0 && (texto[i - 1] == ' ' || texto[i - 1] == '-' || texto[i - 1] == '/')) {
                return false;
            }
        } else {
            return false;
        }
    }
    return (letras >= 2);
}

bool esNumeroAfiliadoValido(const std::string& texto) {
    if (!esCadenaSegura(texto, 25)) return false;
    std::string up = aMayusculasAscii(texto);
    if (up == "S/N") return true;

    if (up.length() < 2 || up.length() > 25) return false;
    if (up.front() == '-' || up.front() == '/' || up.back() == '-' || up.back() == '/') return false;

    int digitos = 0;
    std::string soloDig = "";
    for (size_t i = 0; i < up.length(); ++i) {
        unsigned char c = static_cast<unsigned char>(up[i]);
        if (std::isdigit(c)) {
            digitos++;
            soloDig += static_cast<char>(c);
        } else if (esLetraAscii(static_cast<char>(c))) {
            continue;
        } else if (c == '-' || c == '/') {
            if (i > 0 && (up[i - 1] == '-' || up[i - 1] == '/')) return false;
        } else {
            return false;
        }
    }
    if (digitos < 2) return false;
    if (sonTodosIguales(soloDig) && soloDig[0] == '0') return false;
    return true;
}

bool esMotivoValido(const std::string& texto) {
    if (!esCadenaSegura(texto, 80)) return false;
    if (texto.length() < 4) return false;
    if (tieneRepeticionAbusiva(texto)) return false;

    int letras = 0;
    for (size_t i = 0; i < texto.length(); ++i) {
        char c = texto[i];
        if (esLetraAscii(c)) {
            letras++;
        } else if (std::isdigit(static_cast<unsigned char>(c)) ||
                   c == ' ' || c == ',' || c == '.' || c == '-' || c == '(' || c == ')') {
            continue;
        } else {
            return false;
        }
    }
    return (letras >= 3);
}

bool esDniValido(const std::string& dni) {
    if (dni.length() < 7 || dni.length() > 8) return false;
    for (size_t i = 0; i < dni.length(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(dni[i]))) return false;
    }
    if (sonTodosIguales(dni)) return false;
    try {
        long long n = std::stoll(dni);
        return (n >= 1000000 && n <= 99999999);
    } catch (...) {
        return false;
    }
}

// Comprueba que la edad sea real (nunca 0, ni negativa, ni mayor al limite)
bool esEdadValida(int edad, int minEdad, int maxEdad) {
    return (edad >= minEdad && edad <= maxEdad);
}

bool esTelefonoValido(const std::string& entrada, std::string& digitosLimpios) {
    digitosLimpios = "";
    if (!esCadenaSegura(entrada, 20)) return false;

    for (size_t i = 0; i < entrada.length(); ++i) {
        unsigned char c = static_cast<unsigned char>(entrada[i]);
        if (std::isdigit(c)) {
            digitosLimpios += static_cast<char>(c);
        } else if (c == '-' || c == ' ' || c == '(' || c == ')' || (c == '+' && i == 0)) {
            continue;
        } else {
            return false;
        }
    }

    if (digitosLimpios.length() < 8 || digitosLimpios.length() > 15) return false;
    if (sonTodosIguales(digitosLimpios)) return false;
    return true;
}

bool esMatriculaValida(const std::string& entrada, std::string& matriculaNormalizada) {
    matriculaNormalizada = "";
    if (!esCadenaSegura(entrada, 12)) return false;
    std::string up = aMayusculasAscii(normalizarEspacios(entrada));
    if (up.length() < 3 || up.length() > 12) return false;
    if (up.front() == '-' || up.back() == '-') return false;

    int letras = 0, digitos = 0, guiones = 0;
    std::string parteNumerica = "";
    bool empezoNumero = false;

    for (size_t i = 0; i < up.length(); ++i) {
        char c = up[i];
        if (esLetraAscii(c)) {
            if (empezoNumero || guiones > 0) return false;
            letras++;
        } else if (std::isdigit(static_cast<unsigned char>(c))) {
            empezoNumero = true;
            digitos++;
            parteNumerica += c;
        } else if (c == '-') {
            if (letras == 0 || empezoNumero || guiones > 0) return false;
            guiones++;
        } else {
            return false;
        }
    }

    if (digitos < 3 || digitos > 7 || letras > 3) return false;
    if (sonTodosIguales(parteNumerica) && parteNumerica[0] == '0') return false;

    if (letras == 0) {
        matriculaNormalizada = "MN-" + parteNumerica;
    } else if (guiones == 0) {
        matriculaNormalizada = up.substr(0, static_cast<size_t>(letras)) + "-" + parteNumerica;
    } else {
        matriculaNormalizada = up;
    }
    return true;
}

bool esFechaCadenaValida(const std::string& entrada) {
    if (entrada.length() != 10 || entrada[2] != '/' || entrada[5] != '/') return false;
    for (size_t i = 0; i < 10; ++i) {
        if (i == 2 || i == 5) continue;
        if (!std::isdigit(static_cast<unsigned char>(entrada[i]))) return false;
    }
    int d = std::stoi(entrada.substr(0, 2));
    int m = std::stoi(entrada.substr(3, 2));
    int a = std::stoi(entrada.substr(6, 4));
    return esFechaValida(d, m, a);
}

bool esHoraCadenaValida(const std::string& entrada) {
    if (entrada.length() != 5 || entrada[2] != ':') return false;
    for (size_t i = 0; i < 5; ++i) {
        if (i == 2) continue;
        if (!std::isdigit(static_cast<unsigned char>(entrada[i]))) return false;
    }
    int h = std::stoi(entrada.substr(0, 2));
    int m = std::stoi(entrada.substr(3, 2));
    if (h < 8 || h > 20 || m < 0 || m > 59) return false;
    if (h == 20 && m > 0) return false;
    return true;
}

bool esUsuarioValido(const std::string& texto) {
    if (texto.length() < 3 || texto.length() > 20) return false;
    if (!esLetraAscii(texto[0])) return false;
    for (size_t i = 0; i < texto.length(); ++i) {
        char c = texto[i];
        if (esLetraAscii(c) || std::isdigit(static_cast<unsigned char>(c))) continue;
        if ((c == '_' || c == '.') && i + 1 < texto.length()) {
            if (texto[i - 1] == '_' || texto[i - 1] == '.') return false;
            continue;
        }
        return false;
    }
    return true;
}

bool esContrasenaValida(const std::string& texto) {
    if (texto.length() < 4 || texto.length() > 32) return false;
    for (size_t i = 0; i < texto.length(); ++i) {
        unsigned char c = static_cast<unsigned char>(texto[i]);
        if (c < 33 || c > 126 || c == '|') return false;
    }
    return true;
}

// Funciones que piden cada dato en pantalla hasta que este bien escrito

int leerEntero(const std::string& mensaje, int min, int max, bool permitirEscComoCero) {
    bool escHabilitado = (permitirEscComoCero && min == 0);
    bool huboError = false;
    while (true) {
        CapturaConsola cap = leerEntradaControlada(mensaje, TipoEntrada::SOLO_DIGITOS, 9, escHabilitado, false);
        if (cap.canceladoEsc && escHabilitado) return 0;

        std::string limpio = normalizarEspacios(cap.texto);
        if (limpio.empty()) {
            mostrarErrorEnSitio(mensaje, "[✕] Debe ingresar un numero entre " + std::to_string(min) + " y " + std::to_string(max) + ".", huboError, cap.lineasExtra);
            continue;
        }

        bool soloDig = true;
        for (size_t i = 0; i < limpio.length(); ++i) {
            if (!std::isdigit(static_cast<unsigned char>(limpio[i]))) {
                soloDig = false;
                break;
            }
        }

        if (soloDig) {
            try {
                long long valor = std::stoll(limpio);
                if (valor >= min && valor <= max) {
                    limpiarAvisoAlAceptar(mensaje, limpio, huboError, cap.lineasExtra);
                    return static_cast<int>(valor);
                }
                mostrarErrorEnSitio(mensaje, "[✕] El valor debe estar entre " + std::to_string(min) + " y " + std::to_string(max) + ".", huboError, cap.lineasExtra);
                continue;
            } catch (...) {
            }
        }
        mostrarErrorEnSitio(mensaje, "[✕] Entrada invalida. Ingrese unicamente digitos numericos.", huboError, cap.lineasExtra);
    }
}

std::string leerNombreOApellido(const std::string& mensaje, bool permitirCancelar) {
    bool huboError = false;
    while (true) {
        CapturaConsola cap = leerEntradaControlada(mensaje, TipoEntrada::SOLO_LETRAS, 40, permitirCancelar, false);
        std::string limpio = normalizarEspacios(cap.texto);
        if (permitirCancelar && (cap.canceladoEsc || limpio == "0")) return "0";
        if (esNombreValido(limpio)) {
            limpiarAvisoAlAceptar(mensaje, limpio, huboError, cap.lineasExtra);
            return limpio;
        }

        mostrarErrorEnSitio(mensaje,
            std::string("[✕] Dato invalido. Solo se permiten letras (minimo 2, sin numeros ni simbolos)") +
            (permitirCancelar ? " o 0/ESC para cancelar" : "") + ".",
            huboError, cap.lineasExtra);
    }
}

std::string leerEspecialidad(const std::string& mensaje, bool permitirCancelar) {
    bool huboError = false;
    while (true) {
        CapturaConsola cap = leerEntradaControlada(mensaje, TipoEntrada::ESPECIALIDAD, 40, permitirCancelar, false);
        std::string limpio = normalizarEspacios(cap.texto);
        if (permitirCancelar && (cap.canceladoEsc || limpio == "0")) return "0";
        if (esEspecialidadValida(limpio)) {
            limpiarAvisoAlAceptar(mensaje, limpio, huboError, cap.lineasExtra);
            return limpio;
        }

        mostrarErrorEnSitio(mensaje,
            std::string("[✕] Especialidad invalida. Solo texto descriptivo sin numeros ni simbolos (ej: Cardiologia)") +
            (permitirCancelar ? " o 0/ESC para cancelar" : "") + ".",
            huboError, cap.lineasExtra);
    }
}

std::string leerObraSocial(const std::string& mensaje, bool permitirCancelar) {
    bool huboError = false;
    while (true) {
        CapturaConsola cap = leerEntradaControlada(mensaje, TipoEntrada::OBRA_SOCIAL, 35, permitirCancelar, false);
        std::string limpio = normalizarEspacios(cap.texto);
        if (permitirCancelar && (cap.canceladoEsc || limpio == "0")) return "0";
        if (esObraSocialValida(limpio)) {
            limpiarAvisoAlAceptar(mensaje, limpio, huboError, cap.lineasExtra);
            return limpio;
        }

        mostrarErrorEnSitio(mensaje,
            std::string("[✕] Obra Social invalida. Debe comenzar con letras (ej: OSDE, PAMI, Particular; sin simbolos)") +
            (permitirCancelar ? " o 0/ESC para cancelar" : "") + ".",
            huboError, cap.lineasExtra);
    }
}

std::string leerNumeroAfiliado(const std::string& mensaje, bool permitirCancelar) {
    bool huboError = false;
    while (true) {
        CapturaConsola cap = leerEntradaControlada(mensaje, TipoEntrada::AFILIADO, 25, permitirCancelar, false);
        std::string limpio = normalizarEspacios(cap.texto);
        if (permitirCancelar && (cap.canceladoEsc || limpio == "0")) return "0";
        if (esNumeroAfiliadoValido(limpio)) {
            std::string norm = aMayusculasAscii(limpio);
            limpiarAvisoAlAceptar(mensaje, norm, huboError, cap.lineasExtra);
            return norm;
        }

        mostrarErrorEnSitio(mensaje,
            std::string("[✕] Nro de afiliado invalido. Ingrese su credencial (ej: 210-987654-1)") +
            (permitirCancelar ? " (0/ESC cancela)" : "") + ".",
            huboError, cap.lineasExtra);
    }
}

std::string leerMotivoConsulta(const std::string& mensaje, bool permitirCancelar) {
    bool huboError = false;
    while (true) {
        CapturaConsola cap = leerEntradaControlada(mensaje, TipoEntrada::MOTIVO, 80, permitirCancelar, false);
        std::string limpio = normalizarEspacios(cap.texto);
        if (permitirCancelar && (cap.canceladoEsc || limpio == "0")) return "0";
        if (esMotivoValido(limpio)) {
            limpiarAvisoAlAceptar(mensaje, limpio, huboError, cap.lineasExtra);
            return limpio;
        }

        mostrarErrorEnSitio(mensaje,
            std::string("[✕] Motivo invalido. Describa la consulta con palabras claras (4 a 80 caracteres, sin simbolos)") +
            (permitirCancelar ? " o 0/ESC para cancelar" : "") + ".",
            huboError, cap.lineasExtra);
    }
}

std::string leerDNI(const std::string& mensaje, bool permitirCancelar) {
    bool huboError = false;
    while (true) {
        CapturaConsola cap = leerEntradaControlada(mensaje, TipoEntrada::SOLO_DIGITOS, 8, permitirCancelar, false);
        std::string limpio = normalizarEspacios(cap.texto);
        if (permitirCancelar && (cap.canceladoEsc || limpio == "0")) return "0";
        if (esDniValido(limpio)) {
            limpiarAvisoAlAceptar(mensaje, limpio, huboError, cap.lineasExtra);
            return limpio;
        }

        mostrarErrorEnSitio(mensaje,
            std::string("[✕] DNI invalido. Debe tener 7 u 8 digitos reales sin puntos (ej: 40123456)") +
            (permitirCancelar ? " o 0/ESC para cancelar" : "") + ".",
            huboError, cap.lineasExtra);
    }
}

// Pide la edad solo en digitos y rechaza 0, negativos o valores fuera del rango permitido.
// Si permitirCancelar es true y tocan ESC, devuelve -1 para cancelar.
int leerEdad(const std::string& mensaje, int minEdad, int maxEdad, bool permitirCancelar) {
    std::string prompt = mensaje + " (" + std::to_string(minEdad) + " a " + std::to_string(maxEdad)
                       + " anos" + (permitirCancelar ? " | ESC cancela" : "") + "): ";
    bool huboError = false;
    while (true) {
        CapturaConsola cap = leerEntradaControlada(prompt, TipoEntrada::SOLO_DIGITOS, 3, permitirCancelar, false);
        if (permitirCancelar && cap.canceladoEsc) {
            return -1;
        }

        std::string limpio = normalizarEspacios(cap.texto);
        bool soloDig = !limpio.empty();
        for (size_t i = 0; i < limpio.length(); ++i) {
            if (!std::isdigit(static_cast<unsigned char>(limpio[i]))) {
                soloDig = false;
                break;
            }
        }

        if (soloDig) {
            try {
                int edad = std::stoi(limpio);
                if (esEdadValida(edad, minEdad, maxEdad)) {
                    limpiarAvisoAlAceptar(prompt, limpio, huboError, cap.lineasExtra);
                    return edad;
                }
                if (edad == 0) {
                    mostrarErrorEnSitio(prompt,
                        "[✕] La edad no puede ser 0. Debe estar entre " + std::to_string(minEdad) + " y " + std::to_string(maxEdad) + " anos.",
                        huboError, cap.lineasExtra);
                } else {
                    mostrarErrorEnSitio(prompt,
                        "[✕] Edad fuera de rango. Debe ser entre " + std::to_string(minEdad) + " y " + std::to_string(maxEdad) + " anos.",
                        huboError, cap.lineasExtra);
                }
                continue;
            } catch (...) {
            }
        }
        mostrarErrorEnSitio(prompt,
            "[✕] Edad invalida. Ingrese solo numeros entre " + std::to_string(minEdad) + " y " + std::to_string(maxEdad) + ".",
            huboError, cap.lineasExtra);
    }
}

std::string leerTelefono(const std::string& mensaje, bool permitirCancelar) {
    bool huboError = false;
    while (true) {
        CapturaConsola cap = leerEntradaControlada(mensaje, TipoEntrada::TELEFONO, 18, permitirCancelar, false);
        std::string limpio = normalizarEspacios(cap.texto);
        if (permitirCancelar && (cap.canceladoEsc || limpio == "0")) return "0";
        std::string digitos;
        if (esTelefonoValido(limpio, digitos)) {
            limpiarAvisoAlAceptar(mensaje, limpio, huboError, cap.lineasExtra);
            return digitos;
        }

        mostrarErrorEnSitio(mensaje,
            std::string("[✕] Telefono invalido. Ingrese entre 8 y 15 digitos validos (ej: 1144556677)") +
            (permitirCancelar ? " o 0/ESC para cancelar" : "") + ".",
            huboError, cap.lineasExtra);
    }
}

// Muestra "MN-" ya escrito en pantalla para que el usuario solo ingrese el numero de matricula
std::string leerMatricula(const std::string& mensaje, bool permitirCancelar) {
    std::string prompt = mensaje + "MN-";
    bool huboError = false;
    while (true) {
        CapturaConsola cap = leerEntradaControlada(prompt, TipoEntrada::SOLO_DIGITOS, 7, permitirCancelar, false);
        std::string limpio = normalizarEspacios(cap.texto);
        if (permitirCancelar && (cap.canceladoEsc || limpio == "0")) return "0";

        std::string norm;
        if (esMatriculaValida(limpio, norm)) {
            limpiarAvisoAlAceptar(prompt, limpio, huboError, cap.lineasExtra);
            return norm;
        }

        mostrarErrorEnSitio(prompt,
            std::string("[✕] Numero de matricula invalido. Ingrese entre 3 y 7 digitos reales (ej: 45120 -> MN-45120)") +
            (permitirCancelar ? " o 0/ESC para cancelar" : "") + ".",
            huboError, cap.lineasExtra);
    }
}

std::string leerFecha(const std::string& mensaje, bool permitirCancelar) {
    std::string prompt = mensaje + " (DD/MM/AAAA - las '/' se ponen solas" + (permitirCancelar ? " | 0/ESC cancela" : "") + "): ";
    bool huboError = false;
    while (true) {
        CapturaConsola cap = leerEntradaControlada(prompt, TipoEntrada::FECHA, 10, permitirCancelar, false);
        std::string limpio = normalizarEspacios(cap.texto);
        if (permitirCancelar && (cap.canceladoEsc || limpio == "0")) return "0";

        // Si entro sin barras (por ejemplo 04122026 desde pruebas) le agregamos las '/'
        if (limpio.length() == 8) {
            bool todosDig = true;
            for (size_t i = 0; i < 8; ++i) {
                if (!std::isdigit(static_cast<unsigned char>(limpio[i]))) { todosDig = false; break; }
            }
            if (todosDig) {
                limpio = limpio.substr(0, 2) + "/" + limpio.substr(2, 2) + "/" + limpio.substr(4, 4);
            }
        }

        if (esFechaCadenaValida(limpio)) {
            limpiarAvisoAlAceptar(prompt, limpio, huboError, cap.lineasExtra);
            return limpio;
        }

        mostrarErrorEnSitio(prompt,
            std::string("[✕] Fecha invalida o imposible. Use DD/MM/AAAA entre 2024 y 2035 (ej: 15/12/2026)") +
            (permitirCancelar ? " o 0/ESC para cancelar" : "") + ".",
            huboError, cap.lineasExtra);
    }
}

std::string leerHora(const std::string& mensaje, bool permitirCancelar) {
    std::string prompt = mensaje + " (HH:MM entre 08:00 y 20:00 - ':' se pone solo" + (permitirCancelar ? " | 0/ESC cancela" : "") + "): ";
    bool huboError = false;
    while (true) {
        CapturaConsola cap = leerEntradaControlada(prompt, TipoEntrada::HORA, 5, permitirCancelar, false);
        std::string limpio = normalizarEspacios(cap.texto);
        if (permitirCancelar && (cap.canceladoEsc || limpio == "0")) return "0";

        // Si entro sin ':' (por ejemplo 0930 desde pruebas) le agregamos el ':'
        if (limpio.length() == 4) {
            bool todosDig = true;
            for (size_t i = 0; i < 4; ++i) {
                if (!std::isdigit(static_cast<unsigned char>(limpio[i]))) { todosDig = false; break; }
            }
            if (todosDig) {
                limpio = limpio.substr(0, 2) + ":" + limpio.substr(2, 2);
            }
        }

        if (esHoraCadenaValida(limpio)) {
            limpiarAvisoAlAceptar(prompt, limpio, huboError, cap.lineasExtra);
            return limpio;
        }

        mostrarErrorEnSitio(prompt,
            "[✕] Horario invalido. Atencion clinica de 08:00 a 20:00 hs (ej: 09:30).",
            huboError, cap.lineasExtra);
    }
}

std::string leerUsuario(const std::string& mensaje, bool permitirCancelar) {
    bool huboError = false;
    while (true) {
        CapturaConsola cap = leerEntradaControlada(mensaje, TipoEntrada::USUARIO, 20, permitirCancelar, false);
        std::string limpio = normalizarEspacios(cap.texto);
        if (permitirCancelar && (cap.canceladoEsc || limpio == "0")) return "0";
        if (esUsuarioValido(limpio)) {
            std::string norm = aMinusculasAscii(limpio);
            limpiarAvisoAlAceptar(mensaje, norm, huboError, cap.lineasExtra);
            return norm;
        }

        mostrarErrorEnSitio(mensaje,
            "[✕] Usuario invalido. Use 3 a 20 caracteres (inicia con letra; solo letras, numeros, '.' o '_').",
            huboError, cap.lineasExtra);
    }
}

std::string leerContrasena(const std::string& mensaje, bool permitirCancelar) {
    bool huboError = false;
    while (true) {
        CapturaConsola cap = leerEntradaControlada(mensaje, TipoEntrada::PASSWORD, 32, permitirCancelar, true);
        if (permitirCancelar && (cap.canceladoEsc || cap.texto == "0")) return "0";
        if (esContrasenaValida(cap.texto)) {
            limpiarAvisoAlAceptar(mensaje, std::string(cap.texto.size(), '*'), huboError, cap.lineasExtra);
            return cap.texto;
        }

        mostrarErrorEnSitio(mensaje,
            "[✕] Contrasena invalida. Use entre 4 y 32 caracteres sin espacios ni '|'.",
            huboError, cap.lineasExtra);
    }
}

bool confirmarAccion(const std::string& mensaje) {
    std::string prompt = mensaje + " (S/N): ";
    bool huboError = false;
    while (true) {
        CapturaConsola cap = leerEntradaControlada(prompt, TipoEntrada::CONFIRMACION, 1, true, false);
        if (cap.canceladoEsc) return false;
        std::string limpio = aMayusculasAscii(normalizarEspacios(cap.texto));
        if (limpio == "S") {
            limpiarAvisoAlAceptar(prompt, "S", huboError, cap.lineasExtra);
            return true;
        }
        if (limpio == "N") {
            limpiarAvisoAlAceptar(prompt, "N", huboError, cap.lineasExtra);
            return false;
        }
        mostrarErrorEnSitio(prompt,
            "[✕] Opcion invalida. Ingrese 'S' para Si o 'N' para No.",
            huboError, cap.lineasExtra);
    }
}

// Muestra el error de negocio un momento (2 segundos) y lo borra solo para volver a pedir el dato limpio
void mostrarErrorBucle(const std::string& mensajeError, bool& huboError, int lineasPrompt) {
    huboError = false;
    if (esConsolaInteractiva()) {
        std::cout << "\033[" << lineasPrompt << "A\r\033[J";
        std::cout << "  " << Colores::ROJO << mensajeError << Colores::RESET << "\n" << std::flush;
#if defined(_WIN32) || defined(_WIN64)
        Sleep(2000);
        while (_kbhit()) _getch();
#endif
        std::cout << "\033[1A\r\033[J" << std::flush;
    } else {
        std::cout << "  " << Colores::ROJO << mensajeError << Colores::RESET << "\n" << std::flush;
    }
}

void pausar() {
    std::cout << "\n  " << Colores::GRIS << "Presione [Enter] para continuar..." << Colores::RESET << std::flush;
#if defined(_WIN32) || defined(_WIN64)
    if (_isatty(_fileno(stdin)) != 0) {
        while (_kbhit()) _getch();
        int tecla = 0;
        do {
            tecla = _getch();
            if (tecla == 0 || tecla == 224) {
                if (_kbhit()) _getch();
            }
        } while (tecla != 13 && tecla != 27 && tecla != 32);
        std::cout << "\n";
        return;
    }
#endif
    std::string dummy;
    std::getline(std::cin, dummy);
}

void limpiarPantalla() {
#if defined(_WIN32) || defined(_WIN64)
    if (_isatty(_fileno(stdout)) != 0) {
        system("cls");
    }
#else
    if (isatty(fileno(stdout)) != 0) {
        system("clear");
    }
#endif
}

} // namespace Validaciones
