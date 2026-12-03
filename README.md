# Trabajo Práctico Final: Sistema de Gestión de Turnos en C++ (MedSys v2.0)

**Carrera:** Analista de Sistemas (2° Año)  
**Materia:** Ingeniería de Software I  
**Institución:** Instituto HILET  

---

## 1. Descripción del Proyecto

**MedSys Clínica Central v2.0** es una aplicación de consola en **C++17** diseñada para gestionar la asignación, control y persistencia de turnos médicos en una clínica o consultorio. Relaciona las entidades principales (**Médicos** y **Pacientes**) mediante la entidad de relación (**Turno**), incorpora **control de acceso por usuario y contraseña** (`Usuario`), **flujo de reserva guiado por especialidad médica**, **validación profunda en dos capas** (bloqueo de símbolos, números en letras, pegado/arrastre de imágenes o archivos) y una estructura propia de **Árbol Binario de Búsqueda (`ArbolABB<T>`)**.

> **Documentación completa para entrega (carpeta `Documentacion/`):**  
> - Manual de Usuario (lenguaje simple), DER, Diccionario de Datos y Documentación Técnica en **[Documentacion/Documentacion_Sistema_Turnos.pdf](Documentacion/Documentacion_Sistema_Turnos.pdf)**  
> - Diagrama Conceptual / DER Borrador en **[Documentacion/DER_Conceptual_Sistema_Turnos.png](Documentacion/DER_Conceptual_Sistema_Turnos.png)**

---

## 2. Diagrama de Clases

```mermaid
classDiagram
    class Persona {
        <<Abstract>>
        #int id
        #string dni
        #string nombre
        #string apellido
        #string telefono
        #bool activo
        #static int totalPersonas
        +mostrarDatos()* void
        +getId() int
        +getDni() string
        +isActivo() bool
        +setActivo(bool) void
        +static getTotalPersonas() int
    }

    class Medico {
        -string matricula
        -string especialidad
        +mostrarDatos() void
        +getMatricula() string
        +getEspecialidad() string
        +friend generarComprobanteTurno()
    }

    class Paciente {
        -string obraSocial
        -string numeroAfiliado
        +mostrarDatos() void
        +getObraSocial() string
        +getNumeroAfiliado() string
        +friend generarComprobanteTurno()
    }

    class Turno {
        -int idTurno
        -int idMedico
        -int idPaciente
        -string fecha
        -string hora
        -string motivo
        -string estado
        +operator==(Turno) bool
        +operator<(Turno) bool
        +operator<<(ostream, Turno) ostream
        +friend generarComprobanteTurno()
    }

    class Usuario {
        -int id
        -string username
        -string passwordHash
        -string nombreCompleto
        -string rol
        -bool activo
        +static calcularHash(string) string
        +verificarContrasena(string) bool
    }

    class ArbolABB~T~ {
        -NodoABB~T~* raiz
        -insertarRec() void
        -inordenRec() void
        -destruirRec() void
        -preordenGuardarRec() void
        -preordenCargarRec() void
        -mostrarGraficoRec() void
        -calcularAlturaRec() int
        +insertar(T) void
        +obtenerInorden() vector~T~
        +imprimirGrafico() void
        +guardarEstructura(string) void
        +cargarEstructura(string) void
    }

    class GestorArchivos~T~ {
        +static guardar(string, vector~T~) void
        +static cargar(string, vector~T~) void
    }

    Persona <|-- Medico
    Persona <|-- Paciente
    Turno --> Medico : asocia por id
    Turno --> Paciente : asocia por id
    ArbolABB ..> Turno : indexa, ordena y persiste
```

---

## 3. Credenciales de Acceso Iniciales

Al iniciar el sistema se presenta una pantalla de **Control de Acceso** (máximo 3 intentos, contraseña oculta con `*` y almacenamiento con hash DJB2 en `data/usuarios.txt`):

| Usuario | Contraseña Inicial | Perfil | Permisos |
| :--- | :--- | :--- | :--- |
| `admin` | `admin123` | `ADMINISTRADOR` | Acceso completo + alta/habilitación de operadores y cambio de clave |
| `recepcion` | `clinica2026` | `RECEPCION` | Gestión completa de médicos, pacientes, turnos, reportes y cambio de su clave |

---

## 4. Requisitos Cumplidos (`Pautas final.pdf` y `Conocimientos/`)

### A. Requisitos Obligatorios
1. **POO, Abstracción y Polimorfismo:** Clase base abstracta `Persona` (`virtual void mostrarDatos() const = 0`), derivadas `Medico` y `Paciente`, entidad relación `Turno` y entidad de seguridad `Usuario`.
2. **Miembros Estáticos:** `static int Persona::totalPersonas` con constructor de copia y destructor para conteo exacto en memoria.
3. **Sobrecarga de Operadores:** `operator==` (detección de solapamientos), `operator<` (clave cronológica para ABB) y `operator<<` (salida formateada).
4. **Función `friend` Justificada:** `generarComprobanteTurno` accede directamente a miembros privados de `Turno`, `Medico` y `Paciente` para emitir el comprobante oficial.
5. **Persistencia en Archivos:** `data/medicos.txt`, `data/pacientes.txt`, `data/turnos.txt`, `data/usuarios.txt` y `data/arbol_turnos.dat`.
6. **ABML/CRUD Completo + Baja Lógica:** Alta, modificación, baja lógica (`activo = false`), reactivación, listado y búsqueda por ID/DNI.
7. **Reglas de Negocio:** Flujo de asignación guiado por **Especialidad Médica** (Paciente → Especialidad → Médico filtrado → Fecha/Hora → Motivo), prohibición de solapamiento de horarios para médico o paciente, prohibición de turnos a entidades inactivas, cancelación y reprogramación.
8. **Templates (de función y de clases):** Función genérica `buscarElementoPorId<T>()` y clases genéricas `ArbolABB<T>` y `GestorArchivos<T>`.
9. **Excepciones Propias:** `ClinicaException` (`std::exception`) con subclases `TurnoOcupadoException`, `EntidadNoEncontradaException`, `DatoInvalidoException`, `ArchivoException`, `ReglaNegocioException` y `AutenticacionException`.
10. **Estructura de Datos Propia:** `ArbolABB<T>` implementado desde cero con nodos, punteros dinámicos y recursión.
11. **Validación Profunda de Entradas:** Doble capa de protección con `_getch()` / `_kbhit()` (lista blanca de caracteres por campo, bloqueo de `Ctrl+V` y pegado/arrastre de imágenes o archivos, navegación con `0` o `ESC`, fechas bisiestas reales, horario 08:00–20:00 y protección contra inyección del delimitador `|`).
12. **Organización:** Código limpio, legible y modularizado en `.h` / `.cpp` fiel al temario de la carpeta `Conocimientos/`.

### B. Opcionales Cumplidos
* **Entidades como librería estática:** `Persona`, `Medico`, `Paciente`, `Turno` y `Usuario` se compilan en `lib/libentidades.a` y se enlazan con `-Llib -lentidades`.
* **Interfaz de consola cuidada:** Diseño clínico Unicode (`╔═╗`, tablas alineadas por ancho visual UTF-8, panel de indicadores en vivo, barras de progreso y paleta ANSI).
* **Recursión justificada:** Inserción, inorden, búsqueda, altura, visualización gráfica, serialización preorden y liberación postorden en `ArbolABB<T>`.
* **Reportes y Estadísticas:** Reportes por fecha, médico y paciente con exportación a `data/`, más tablero visual con tasas y demanda por especialidad.
* **Persistencia de la estructura de datos:** Topología exacta del árbol guardada y restaurada desde `data/arbol_turnos.dat`.

---

## 5. Compilación y Ejecución

### Opción 1 — Script automático en Windows:
```powershell
.\compilar.bat
```
*(Compila las entidades en `lib/libentidades.a`, enlaza `sistema_turnos.exe` y lo inicia automáticamente).*

### Opción 2 — Con Makefile:
```bash
make
.\sistema_turnos.exe
```

### Opción 3 — Con CMake / Visual Studio:
Abrir la carpeta del proyecto en Visual Studio 2022 y ejecutar `▶ Iniciar`.
