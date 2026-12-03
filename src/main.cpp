#include "../include/InterfazUI.h"
#include <iostream>

// =========================================================================
// PUNTO 9 - ORGANIZACION EN .h / .cpp  +  PUNTO 6 - TRY / CATCH GLOBAL
// =========================================================================
int main() {
    try {
        // Arranca el programa creando la pantalla principal
        InterfazUI aplicacion;
        aplicacion.ejecutar();
    } catch (const std::exception& e) {
        // Si se escapa algun error raro lo agarramos aca para que no se cierre de golpe
        std::cerr << "\n[ERROR CRITICO NO CONTROLADO] " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "\n[ERROR DESCONOCIDO] El programa debio cerrarse de emergencia." << std::endl;
        return 2;
    }

    return 0;
}

