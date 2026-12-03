cmake_minimum_required(VERSION 3.15)
project(sistema_turnos LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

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
