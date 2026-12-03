#ifndef ARBOL_ABB_H
#define ARBOL_ABB_H

#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include "Colores.h"

// =========================================================================
// PUNTO 7 - ESTRUCTURA DE DATOS PROPIA (Arbol ABB) + PUNTO 5 - TEMPLATES
// =========================================================================
// Nodo del arbol binario de busqueda
// Usamos template para poder guardar cualquier tipo de objeto adentro
template <typename T>
struct NodoABB {
    T dato;
    NodoABB<T>* izq;
    NodoABB<T>* der;

    NodoABB(const T& valor) : dato(valor), izq(nullptr), der(nullptr) {}
};

// Arbol binario de busqueda hecho con punteros y recursion
template <typename T>
class ArbolABB {
private:
    NodoABB<T>* raiz;
    int cantidadElementos;

    // =====================================================================
    // OPCIONAL 3 - RECURSION APLICADA (Insertar, inorden, buscar, destruir)
    // =====================================================================
    // Mete un elemento nuevo: si es menor va a la izquierda, si no a la derecha
    void insertarRec(NodoABB<T>*& nodo, const T& valor) {
        if (nodo == nullptr) {
            nodo = new NodoABB<T>(valor);
            cantidadElementos++;
            return;
        }

        if (valor < nodo->dato) {
            insertarRec(nodo->izq, valor);
        } else {
            insertarRec(nodo->der, valor);
        }
    }

    // Recorre izquierda, raiz y derecha para sacar todo ordenado por fecha
    void inordenRec(NodoABB<T>* nodo, std::vector<T>& resultado) const {
        if (nodo != nullptr) {
            inordenRec(nodo->izq, resultado);
            resultado.push_back(nodo->dato);
            inordenRec(nodo->der, resultado);
        }
    }

    // Busca un elemento de forma recursiva bajando por el arbol
    NodoABB<T>* buscarRec(NodoABB<T>* nodo, const T& valor) const {
        if (nodo == nullptr) {
            return nullptr;
        }
        if (nodo->dato == valor) {
            return nodo;
        }
        if (valor < nodo->dato) {
            return buscarRec(nodo->izq, valor);
        } else {
            return buscarRec(nodo->der, valor);
        }
    }

    // Borra primero los hijos y despues el nodo para no dejar memoria colgada
    void destruirRec(NodoABB<T>* nodo) {
        if (nodo != nullptr) {
            destruirRec(nodo->izq);
            destruirRec(nodo->der);
            delete nodo;
        }
    }

    // =====================================================================
    // OPCIONAL 5 - PERSISTENCIA DE LA ESTRUCTURA DE DATOS (arbol_turnos.dat)
    // =====================================================================
    // Guarda el arbol en un archivo anotando "#" donde no hay hijo
    void preordenGuardarRec(NodoABB<T>* nodo, std::ofstream& arch) const {
        if (nodo == nullptr) {
            arch << "#\n"; // marca que esta rama esta vacia
            return;
        }
        arch << nodo->dato.toLineaArchivo() << "\n";
        preordenGuardarRec(nodo->izq, arch);
        preordenGuardarRec(nodo->der, arch);
    }

    // Vuelve a armar el arbol leyendo el archivo que guardamos antes
    void preordenCargarRec(NodoABB<T>*& nodo, std::ifstream& arch) {
        std::string linea;
        if (!std::getline(arch, linea)) {
            nodo = nullptr;
            return;
        }
        if (!linea.empty() && linea.back() == '\r') {
            linea.pop_back();
        }
        if (linea.empty() || linea == "#") {
            nodo = nullptr;
            return;
        }
        T valor = T::fromLineaArchivo(linea);
        nodo = new NodoABB<T>(valor);
        cantidadElementos++;
        preordenCargarRec(nodo->izq, arch);
        preordenCargarRec(nodo->der, arch);
    }

    // Dibuja el arbol acostado en la consola para que se vean las ramas
    void mostrarGraficoRec(NodoABB<T>* nodo, const std::string& prefijo, bool esIzquierdo, bool esRaiz) const {
        if (nodo == nullptr) return;

        if (nodo->der != nullptr) {
            mostrarGraficoRec(nodo->der, prefijo + (esRaiz ? "    " : (esIzquierdo ? "│   " : "    ")), false, false);
        }

        std::string est = nodo->dato.getEstado();
        std::string colEst = Colores::AMARILLO;
        if (est == "ATENDIDO") colEst = Colores::VERDE;
        else if (est == "CANCELADO") colEst = Colores::ROJO;

        std::cout << "  " << Colores::GRIS_SUAVE << prefijo;
        if (esRaiz) {
            std::cout << Colores::CIAN << "◉ ";
        } else {
            std::cout << (esIzquierdo ? "└── " : "┌── ");
        }
        std::cout << Colores::BLANCO << "[Turno #" << nodo->dato.getIdTurno() << "] "
                  << Colores::CIAN << nodo->dato.getFecha() << " " << nodo->dato.getHora() << " hs "
                  << colEst << "(" << est << ")" << Colores::RESET << "\n";

        if (nodo->izq != nullptr) {
            mostrarGraficoRec(nodo->izq, prefijo + (esRaiz ? "    " : (esIzquierdo ? "    " : "│   ")), true, false);
        }
    }

    // Cuenta cuantos niveles tiene el arbol usando recursion
    int calcularAlturaRec(NodoABB<T>* nodo) const {
        if (nodo == nullptr) return 0;
        int hIzq = calcularAlturaRec(nodo->izq);
        int hDer = calcularAlturaRec(nodo->der);
        return 1 + (hIzq > hDer ? hIzq : hDer);
    }

public:
    ArbolABB() : raiz(nullptr), cantidadElementos(0) {}

    ~ArbolABB() {
        vaciar();
    }

    ArbolABB(const ArbolABB&) = delete;
    ArbolABB& operator=(const ArbolABB&) = delete;

    void insertar(const T& valor) {
        insertarRec(raiz, valor);
    }

    std::vector<T> obtenerInorden() const {
        std::vector<T> lista;
        inordenRec(raiz, lista);
        return lista;
    }

    bool buscar(const T& buscado, T& encontrado) const {
        NodoABB<T>* res = buscarRec(raiz, buscado);
        if (res != nullptr) {
            encontrado = res->dato;
            return true;
        }
        return false;
    }

    void vaciar() {
        destruirRec(raiz);
        raiz = nullptr;
        cantidadElementos = 0;
    }

    int getCantidad() const {
        return cantidadElementos;
    }

    int getAltura() const {
        return calcularAlturaRec(raiz);
    }

    bool estaVacio() const {
        return raiz == nullptr;
    }

    // Muestra el dibujo del arbol en pantalla
    void imprimirGrafico() const {
        if (raiz == nullptr) {
            std::cout << "  " << Colores::GRIS << "(El arbol binario de turnos se encuentra vacio)\n" << Colores::RESET;
            return;
        }
        mostrarGraficoRec(raiz, "", false, true);
    }

    // Guarda y carga el arbol en un archivo
    void guardarEstructura(const std::string& ruta) const {
        std::ofstream arch(ruta, std::ios::out | std::ios::trunc);
        if (arch.is_open()) {
            preordenGuardarRec(raiz, arch);
            arch.close();
        }
    }

    void cargarEstructura(const std::string& ruta) {
        vaciar();
        std::ifstream arch(ruta, std::ios::in);
        if (arch.is_open()) {
            preordenCargarRec(raiz, arch);
            arch.close();
        }
    }
};

#endif // ARBOL_ABB_H
