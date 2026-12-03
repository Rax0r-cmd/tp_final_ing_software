#ifndef COLORES_H
#define COLORES_H

#include <iostream>
#include <string>

#if defined(_WIN32) || defined(_WIN64)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

// =========================================================================
// OPCIONAL 2 - INTERFAZ DE CONSOLA CUIDADA (Colores ANSI y tablas alineadas)
// =========================================================================
// Colores para la consola y funciones simples para que las tablas queden bien derechas
namespace Colores {
    const std::string RESET       = "\033[0m";
    const std::string NEGRITA     = "\033[1m";
    const std::string TENUE       = "\033[2m";
    const std::string SUBRAYADO   = "\033[4m";

    // Colores para letras
    const std::string ROJO        = "\033[38;5;203m";
    const std::string VERDE       = "\033[38;5;42m";
    const std::string AMARILLO    = "\033[38;5;214m";
    const std::string AZUL        = "\033[38;5;75m";
    const std::string AZUL_OSCURO = "\033[38;5;33m";
    const std::string MAGENTA     = "\033[38;5;177m";
    const std::string CIAN        = "\033[38;5;45m";
    const std::string TURQUESA    = "\033[38;5;44m";
    const std::string BLANCO      = "\033[1;97m";
    const std::string GRIS        = "\033[38;5;245m";
    const std::string GRIS_SUAVE  = "\033[38;5;240m";

    // Colores de fondo para los titulos
    const std::string BG_HEADER   = "\033[48;5;23m\033[1;97m";
    const std::string BG_BADGE_OK = "\033[48;5;22m\033[1;97m";
    const std::string BG_BADGE_WN = "\033[48;5;130m\033[1;97m";
    const std::string BG_BADGE_ER = "\033[48;5;124m\033[1;97m";
    const std::string BG_FILA     = "\033[48;5;235m";

    // Activa los colores y los simbolos de bordes en la consola de Windows
    inline void activarColoresWindows() {
#if defined(_WIN32) || defined(_WIN64)
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);

        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        if (hOut != INVALID_HANDLE_VALUE) {
            DWORD dwMode = 0;
            if (GetConsoleMode(hOut, &dwMode)) {
                dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
                SetConsoleMode(hOut, dwMode);
            }
        }
#endif
    }

    // Cuenta cuantas letras se ven de verdad en pantalla (sin contar los codigos de color)
    inline size_t longitudVisual(const std::string& texto) {
        size_t columnas = 0;
        for (size_t i = 0; i < texto.size(); ) {
            unsigned char c = static_cast<unsigned char>(texto[i]);
            // Saltea los codigos de color
            if (c == 0x1B && i + 1 < texto.size() && texto[i + 1] == '[') {
                i += 2;
                while (i < texto.size() && texto[i] != 'm') {
                    ++i;
                }
                if (i < texto.size()) ++i;
                continue;
            }
            // Avanza de a una letra aunque ocupe mas de un byte
            if ((c & 0x80) == 0x00) {
                i += 1;
            } else if ((c & 0xE0) == 0xC0) {
                i += 2;
            } else if ((c & 0xF0) == 0xE0) {
                i += 3;
            } else if ((c & 0xF8) == 0xF0) {
                i += 4;
            } else {
                i += 1;
            }
            columnas++;
        }
        return columnas;
    }

    // Corta el texto si es muy largo y le pone un punto al final para que entre en la columna
    inline std::string truncarVisual(const std::string& texto, size_t maxCols) {
        if (longitudVisual(texto) <= maxCols) return texto;
        if (maxCols <= 1) return ".";

        std::string res;
        size_t cols = 0;
        size_t limite = maxCols - 1;
        bool usoAnsi = false;
        for (size_t i = 0; i < texto.size(); ) {
            unsigned char c = static_cast<unsigned char>(texto[i]);
            if (c == 0x1B && i + 1 < texto.size() && texto[i + 1] == '[') {
                size_t start = i;
                i += 2;
                while (i < texto.size() && texto[i] != 'm') ++i;
                if (i < texto.size()) ++i;
                res.append(texto, start, i - start);
                usoAnsi = true;
                continue;
            }
            if (cols >= limite) break;
            size_t len = 1;
            if ((c & 0x80) == 0x00) len = 1;
            else if ((c & 0xE0) == 0xC0) len = 2;
            else if ((c & 0xF0) == 0xE0) len = 3;
            else if ((c & 0xF8) == 0xF0) len = 4;

            if (i + len > texto.size()) break;
            res.append(texto, i, len);
            i += len;
            cols++;
        }
        res += ".";
        if (usoAnsi) res += RESET;
        return res;
    }

    // Agrega espacios a la derecha hasta completar el ancho de la columna
    inline std::string padDerecha(const std::string& texto, size_t ancho) {
        std::string ajustado = truncarVisual(texto, ancho);
        size_t vis = longitudVisual(ajustado);
        if (vis < ancho) {
            return ajustado + std::string(ancho - vis, ' ');
        }
        return ajustado;
    }

    // Centra un texto agregando espacios a los costados
    inline std::string padCentrar(const std::string& texto, size_t ancho) {
        size_t vis = longitudVisual(texto);
        if (vis >= ancho) return truncarVisual(texto, ancho);
        size_t izq = (ancho - vis) / 2;
        size_t der = ancho - vis - izq;
        return std::string(izq, ' ') + texto + std::string(der, ' ');
    }

    // Repite un dibujito (como "─" o "═") varias veces para armar las lineas de las cajas
    inline std::string repetir(const std::string& simbolo, size_t veces) {
        std::string out;
        out.reserve(simbolo.size() * veces);
        for (size_t i = 0; i < veces; ++i) {
            out += simbolo;
        }
        return out;
    }
}

#endif // COLORES_H
