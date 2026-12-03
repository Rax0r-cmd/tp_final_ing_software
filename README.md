# Sistema de Gestión de Turnos Médicos — MedSys v2.0

<p align="left">
  <img src="https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++17" />
  <img src="https://img.shields.io/badge/MinGW%20%2F%20GCC-Compiler-A42E2B?style=for-the-badge&logo=gnu&logoColor=white" alt="GCC" />
  <img src="https://img.shields.io/badge/CMake-3.15+-064F8C?style=for-the-badge&logo=cmake&logoColor=white" alt="CMake" />
  <img src="https://img.shields.io/badge/Makefile-GNU%20Make-427819?style=for-the-badge&logo=gnu&logoColor=white" alt="Makefile" />
  <img src="https://img.shields.io/badge/Windows-Console%20App-0078D6?style=for-the-badge&logo=windows&logoColor=white" alt="Windows" />
  <img src="https://img.shields.io/badge/Estado-Finalizado-2EA44F?style=for-the-badge" alt="Finalizado" />
</p>

**Carrera:** Analista de Sistemas (2° Año)  
**Materia:** Ingeniería de Software I  
**Institución:** Instituto HILET  

---

## 1. Descripción del Proyecto

**MedSys Clínica Central v2.0** es una aplicación de consola desarrollada en **C++17** para gestionar médicos, pacientes, usuarios y la agenda de turnos de una clínica o consultorio. Incorpora **control de acceso por usuario y contraseña**, **reserva guiada por especialidad médica**, **validación profunda en dos capas** (bloqueo de símbolos, números en letras y pegado/arrastre de archivos o imágenes) y un **Árbol Binario de Búsqueda (`ArbolABB<T>`)** implementado desde cero con recursión y persistencia en disco.

> **Documentación completa (carpeta `Documentacion/` — PDFs independientes):**  
> - **1. Manual de Usuario** (vocabulario cotidiano para dirección y recepción): [Documentacion/Manual_de_Usuario.pdf](Documentacion/Manual_de_Usuario.pdf)  
> - **2. Diccionario de Datos y DER** (DER conceptual, DER detallado, entidades y archivos): [Documentacion/Diccionario_de_Datos.pdf](Documentacion/Diccionario_de_Datos.pdf)  
> - **3. Manual de Desarrollo** (arquitectura, UML, pautas, validaciones, ABB y compilación): [Documentacion/Manual_de_Desarrollo.pdf](Documentacion/Manual_de_Desarrollo.pdf)  
> - **4. Guía Rápida de Defensa Oral** (mapa de archivos y líneas exactas para cada punto de las pautas): [Documentacion/Guia_Defensa_Oral.pdf](Documentacion/Guia_Defensa_Oral.pdf)

---

## 2. Diagrama Conceptual / DER Borrador

![Diagrama Conceptual / DER Borrador](Documentacion/DER_Conceptual_Sistema_Turnos.png)

---

## 3. Diagrama Entidad-Relación Detallado

![Diagrama Entidad-Relación Detallado](Documentacion/DER_Detallado_Sistema_Turnos.png)

---

## 4. Diagrama de Clases UML

![Diagrama de Clases UML](Documentacion/Diagrama_Clases_UML.png)

---

## 5. Credenciales de Acceso Iniciales

Al iniciar el sistema se solicita iniciar sesión (máximo 3 intentos, contraseña oculta con `*` y guardada con hash en `data/usuarios.txt`):

| Usuario | Contraseña Inicial | Perfil | Permisos |
| :--- | :--- | :--- | :--- |
| `admin` | `admin123` | `ADMINISTRADOR` | Acceso completo + alta y habilitación de operadores + cambio de clave |
| `recepcion` | `clinica2026` | `RECEPCION` | Gestión completa de médicos, pacientes, turnos, reportes y cambio de clave |

---

## 6. Requisitos Cumplidos (`Pautas final.pdf` y `Conocimientos/`)

### A. Requisitos Obligatorios
1. **POO, Abstracción y Polimorfismo:** Clase base abstracta `Persona` (`virtual void mostrarDatos() const = 0`), derivadas `Medico` y `Paciente`, clase relación `Turno` y clase `Usuario`.
2. **Miembros Estáticos:** `static int Persona::totalPersonas` mantenido en constructores, constructor de copia y destructor.
3. **Sobrecarga de Operadores:** `operator==` (detección de solapamientos), `operator<` (orden cronológico en el ABB) y `operator<<` (impresión en consola).
4. **Función `friend`:** `generarComprobanteTurno` accede directamente a miembros privados de `Turno`, `Medico` y `Paciente` para emitir el comprobante oficial.
5. **Persistencia en Archivos:** `data/medicos.txt`, `data/pacientes.txt`, `data/turnos.txt`, `data/usuarios.txt` y `data/arbol_turnos.dat`.
6. **ABML/CRUD Completo + Baja Lógica:** Alta, modificación, baja lógica (`activo = false`), reactivación, listado y búsqueda por ID o DNI.
7. **Reglas de Negocio y Coherencia Lógica:** Flujo de reserva guiado por **Especialidad Médica** (Paciente → Especialidad → Médico filtrado → Fecha/Hora → Motivo), control contra horarios superpuestos y **fechas/horas pasadas**, coherencia **edad ↔ especialidad** (Pediatría ≤ 18 años, Geriatría ≥ 60 años), **identidad única por DNI** entre médicos y pacientes, bloqueo de **auto-atención** (un médico no puede sacarse turno consigo mismo), coherencia Obra Social ↔ Afiliado, estados definitivos (`ATENDIDO`/`CANCELADO`) y bloqueo de baja lógica mientras existan turnos `PENDIENTE`s.
8. **Templates (de función y de clases):** Función template `buscarElementoPorId<T>()` y clases template `ArbolABB<T>` y `GestorArchivos<T>`.
9. **Excepciones Propias:** `ClinicaException` (`std::exception`) con subclases `TurnoOcupadoException`, `EntidadNoEncontradaException`, `DatoInvalidoException`, `ArchivoException`, `ReglaNegocioException` y `AutenticacionException`.
10. **Estructura de Datos Propia:** `ArbolABB<T>` implementado desde cero con nodos, punteros dinámicos y recursión.
11. **Validación Profunda de Entradas:** Control tecla a tecla con `_getch()` / `_kbhit()`, bloqueo de `Ctrl+V` y pegado/arrastre de imágenes o archivos, atajo `0` / `ESC` para volver atrás, **edades válidas** (`1–105` años en pacientes y `22–90` años en médicos, rechazando `0` o valores imposibles), prefijo **`MN-` automático** en matrícula, inserción automática de **`/` en fechas** y **`:` en horas** al tipear, fechas reales (con bisiestos), franja horaria `08:00–20:00` y bloqueo del separador `|`.
12. **Organización y Comentarios:** Código modular en `.h` / `.cpp` con comentarios claros y sencillos.

### B. Opcionales Cumplidos
* **Entidades como librería estática:** `Persona`, `Medico`, `Paciente`, `Turno` y `Usuario` se compilan en `lib/libentidades.a` y se enlazan con `-Llib -lentidades`.
* **Interfaz de consola cuidada:** Tablas Unicode alineadas por ancho visual UTF-8, panel de indicadores en vivo, barras de estadísticas y limpieza de pantalla.
* **Recursión justificada:** Inserción, recorrido inorden, búsqueda, altura, gráfico jerárquico, serialización preorden y liberación postorden en `ArbolABB<T>`.
* **Reportes y Estadísticas:** Reportes por fecha, médico y paciente exportables a `data/`, más estadísticas por estado y especialidad.
* **Persistencia de la estructura de datos:** Topología del árbol guardada y restaurada desde `data/arbol_turnos.dat`.

---

## 7. Estructura del Proyecto

```text
TP_Final_Ing_software/
├── include/          # Encabezados (.h) de entidades, arbol ABB, validaciones, servicio y UI
├── src/              # Implementaciones (.cpp)
├── data/             # Archivos de persistencia (.txt y arbol_turnos.dat)
├── Documentacion/    # 3 PDFs independientes (Manual de Usuario, Diccionario de Datos, Manual de Desarrollo) y diagramas
├── lib/              # Libreria estatica generada (libentidades.a)
├── compilar.bat      # Script de compilacion y ejecucion automatica en Windows
├── Makefile          # Compilacion con GNU Make
├── CMakeLists.txt    # Configuracion para Visual Studio / CMake
└── README.md
```

---

## 8. Compilación y Ejecución

### Opción 1 — Script automático en Windows:
```powershell
.\compilar.bat
```
*(Compila las entidades en `lib/libentidades.a`, enlaza `sistema_turnos.exe` y lo inicia).*

### Opción 2 — Con Makefile:
```bash
make
.\sistema_turnos.exe
```

### Opción 3 — Con CMake / Visual Studio:
Abrir la carpeta del proyecto en Visual Studio 2022 y ejecutar `▶ Iniciar`.
