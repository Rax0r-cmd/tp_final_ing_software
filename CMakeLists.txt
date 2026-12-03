cmake_minimum_required(VERSION 3.15)
project(sistema_turnos LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# En Visual Studio (MSVC) activamos UTF-8 para que las tablas Unicode se vean bien
if (MSVC)
    add_compile_options(/utf-8)
endif()

include_directories(include)

# =========================================================================
# OPCIONAL 1 - CADA ENTIDAD COMPILADA COMO LIBRERIA ESTATICA IMPORTADA
# =========================================================================
# Libreria con todas las clases de entidades juntas
add_library(entidades STATIC
    src/Persona.cpp
    src/Medico.cpp
    src/Paciente.cpp
    src/Turno.cpp
    src/Usuario.cpp
)

# Ejecutable principal del programa
add_executable(sistema_turnos
    src/Validaciones.cpp
    src/ClinicaServicio.cpp
    src/InterfazUI.cpp
    src/main.cpp
)

# Conectamos la libreria de entidades con el programa principal
target_link_libraries(sistema_turnos PRIVATE entidades)

# Carpeta de trabajo en la raiz para encontrar data/ al ejecutar desde Visual Studio
set_target_properties(sistema_turnos PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
)
