#include "../include/ClinicaServicio.h"
#include "../include/GestorArchivos.h"
#include "../include/Excepciones.h"
#include "../include/Validaciones.h"
#include <algorithm>
#include <iostream>
#include <fstream>
#include <set>
#include <map>

ClinicaServicio::ClinicaServicio() {
    cargarDatos();
}

ClinicaServicio::~ClinicaServicio() {
    try {
        guardarDatos();
    } catch (...) {
        // En el destructor no tiramos errores para que el programa cierre bien
    }
}

void ClinicaServicio::sincronizarArbol() {
    arbolTurnos.vaciar();
    for (const auto& t : turnos) {
        arbolTurnos.insertar(t);
    }
    arbolTurnos.guardarEstructura(rutaArbol);
}

void ClinicaServicio::inicializarUsuariosPorDefecto() {
    if (!usuarios.empty()) return;

    usuarios.push_back(Usuario(
        1,
        "admin",
        Usuario::calcularHash("admin123"),
        "Administrador General",
        "ADMINISTRADOR",
        true
    ));
    usuarios.push_back(Usuario(
        2,
        "recepcion",
        Usuario::calcularHash("clinica2026"),
        "Recepcion Central",
        "RECEPCION",
        true
    ));
    GestorArchivos<Usuario>::guardar(rutaUsuarios, usuarios);
}

// =========================================================================
// PUNTO 2 - PERSISTENCIA EN ARCHIVOS (Carga al iniciar y guardado en disco)
// =========================================================================
void ClinicaServicio::cargarDatos() {
    try {
        GestorArchivos<Medico>::cargar(rutaMedicos, medicos);
        GestorArchivos<Paciente>::cargar(rutaPacientes, pacientes);
        GestorArchivos<Turno>::cargar(rutaTurnos, turnos);
        GestorArchivos<Usuario>::cargar(rutaUsuarios, usuarios);

        if (usuarios.empty()) {
            inicializarUsuariosPorDefecto();
        }

        // Cargamos el arbol desde su archivo si ya existe y tiene datos
        std::ifstream fArbol(rutaArbol);
        if (fArbol.is_open() && fArbol.peek() != std::ifstream::traits_type::eof()) {
            fArbol.close();
            arbolTurnos.cargarEstructura(rutaArbol);
            // Si tocaron turnos.txt a mano y no coincide la cantidad, lo rearmamos
            if (static_cast<size_t>(arbolTurnos.getCantidad()) != turnos.size()) {
                sincronizarArbol();
            }
        } else {
            if (fArbol.is_open()) fArbol.close();
            sincronizarArbol();
        }
    } catch (const ArchivoException& e) {
        std::cerr << "[Aviso] " << e.what() << "\n";
    }
}

void ClinicaServicio::guardarDatos() {
    GestorArchivos<Medico>::guardar(rutaMedicos, medicos);
    GestorArchivos<Paciente>::guardar(rutaPacientes, pacientes);
    GestorArchivos<Turno>::guardar(rutaTurnos, turnos);
    GestorArchivos<Usuario>::guardar(rutaUsuarios, usuarios);
    arbolTurnos.guardarEstructura(rutaArbol);
}

int ClinicaServicio::obtenerSiguienteIdMedico() const {
    int maxId = 0;
    for (const auto& m : medicos) {
        if (m.getId() > maxId) maxId = m.getId();
    }
    return maxId + 1;
}

int ClinicaServicio::obtenerSiguienteIdPaciente() const {
    int maxId = 0;
    for (const auto& p : pacientes) {
        if (p.getId() > maxId) maxId = p.getId();
    }
    return maxId + 1;
}

int ClinicaServicio::obtenerSiguienteIdTurno() const {
    int maxId = 0;
    for (const auto& t : turnos) {
        if (t.getIdTurno() > maxId) maxId = t.getIdTurno();
    }
    return maxId + 1;
}

int ClinicaServicio::obtenerSiguienteIdUsuario() const {
    int maxId = 0;
    for (const auto& u : usuarios) {
        if (u.getId() > maxId) maxId = u.getId();
    }
    return maxId + 1;
}

// Parte de login y usuarios

Usuario ClinicaServicio::autenticarUsuario(const std::string& username, const std::string& clavePlana) const {
    std::string userNorm = Validaciones::aMinusculasAscii(Validaciones::normalizarEspacios(username));
    for (const auto& u : usuarios) {
        if (u.getUsername() == userNorm) {
            if (!u.isActivo()) {
                throw AutenticacionException("La cuenta '" + userNorm + "' se encuentra deshabilitada. Contacte al administrador.");
            }
            if (!u.verificarContrasena(clavePlana)) {
                throw AutenticacionException("Usuario o contrasena incorrectos.");
            }
            return u;
        }
    }
    throw AutenticacionException("Usuario o contrasena incorrectos.");
}

void ClinicaServicio::cambiarContrasena(const std::string& username, const std::string& claveActual, const std::string& claveNueva) {
    if (!Validaciones::esContrasenaValida(claveNueva)) {
        throw DatoInvalidoException("La nueva contrasena no cumple con los requisitos de seguridad.");
    }
    Usuario* u = buscarUsuarioPorUsername(username);
    if (!u) {
        throw EntidadNoEncontradaException("No se encontro la cuenta de usuario.");
    }
    if (!u->verificarContrasena(claveActual)) {
        throw AutenticacionException("La contrasena actual ingresada es incorrecta.");
    }
    if (claveActual == claveNueva) {
        throw ReglaNegocioException("La nueva contrasena debe ser diferente a la actual.");
    }
    u->setPasswordHash(Usuario::calcularHash(claveNueva));
    guardarDatos();
}

void ClinicaServicio::agregarUsuario(const std::string& username, const std::string& clavePlana,
                                     const std::string& nombreCompleto, const std::string& rol) {
    std::string userNorm = Validaciones::aMinusculasAscii(Validaciones::normalizarEspacios(username));
    if (!Validaciones::esUsuarioValido(userNorm)) {
        throw DatoInvalidoException("El nombre de usuario no tiene un formato valido.");
    }
    if (!Validaciones::esContrasenaValida(clavePlana)) {
        throw DatoInvalidoException("La contrasena debe tener entre 4 y 32 caracteres validos.");
    }
    if (!Validaciones::esNombreValido(nombreCompleto)) {
        throw DatoInvalidoException("El nombre completo del operador solo puede contener letras.");
    }
    if (rol != "ADMINISTRADOR" && rol != "RECEPCION") {
        throw DatoInvalidoException("Rol de usuario invalido.");
    }
    if (buscarUsuarioPorUsername(userNorm) != nullptr) {
        throw ReglaNegocioException("El nombre de usuario '" + userNorm + "' ya se encuentra registrado.");
    }

    int nuevoId = obtenerSiguienteIdUsuario();
    usuarios.push_back(Usuario(nuevoId, userNorm, Usuario::calcularHash(clavePlana), nombreCompleto, rol, true));
    guardarDatos();
}

void ClinicaServicio::cambiarEstadoUsuario(int idUsuario, bool nuevoEstado, const std::string& usernameActual) {
    Usuario* u = buscarUsuarioPorId(idUsuario);
    if (!u) {
        throw EntidadNoEncontradaException("No existe ningun operador con el ID especificado.");
    }
    if (!nuevoEstado && u->getUsername() == usernameActual) {
        throw ReglaNegocioException("No puede deshabilitar su propia cuenta mientras la sesion esta activa.");
    }
    if (!nuevoEstado && u->getRol() == "ADMINISTRADOR") {
        int adminsActivos = 0;
        for (const auto& otro : usuarios) {
            if (otro.isActivo() && otro.getRol() == "ADMINISTRADOR") adminsActivos++;
        }
        if (adminsActivos <= 1) {
            throw ReglaNegocioException("No se puede deshabilitar al unico administrador activo del sistema.");
        }
    }
    if (u->isActivo() == nuevoEstado) {
        throw ReglaNegocioException(nuevoEstado ? "La cuenta ya se encuentra activa." : "La cuenta ya se encuentra deshabilitada.");
    }
    u->setActivo(nuevoEstado);
    guardarDatos();
}

Usuario* ClinicaServicio::buscarUsuarioPorUsername(const std::string& username) {
    std::string userNorm = Validaciones::aMinusculasAscii(Validaciones::normalizarEspacios(username));
    for (auto& u : usuarios) {
        if (u.getUsername() == userNorm) return &u;
    }
    return nullptr;
}

Usuario* ClinicaServicio::buscarUsuarioPorId(int id) {
    // Usamos la funcion template generica para buscar por ID
    return buscarElementoPorId(usuarios, id);
}

const std::vector<Usuario>& ClinicaServicio::getUsuarios() const {
    return usuarios;
}

// =========================================================================
// PUNTO 3 - ABML / CRUD DE MEDICOS (Alta, modificacion, baja logica, busqueda)
// =========================================================================
// Parte de medicos

void ClinicaServicio::agregarMedico(const std::string& dni, const std::string& nombre,
                                   const std::string& apellido, int edad, const std::string& telefono,
                                   const std::string& matricula, const std::string& especialidad) {
    std::string telLimpio, matNorm;
    if (!Validaciones::esDniValido(dni)) {
        throw DatoInvalidoException("DNI invalido para alta de medico.");
    }
    if (!Validaciones::esNombreValido(nombre) || !Validaciones::esNombreValido(apellido)) {
        throw DatoInvalidoException("Nombre o apellido del medico contiene caracteres no permitidos.");
    }
    if (!Validaciones::esEdadValida(edad, 22, 90)) {
        throw DatoInvalidoException("La edad del medico debe estar entre 22 y 90 anos.");
    }
    if (!Validaciones::esTelefonoValido(telefono, telLimpio)) {
        throw DatoInvalidoException("Numero de telefono invalido.");
    }
    if (!Validaciones::esMatriculaValida(matricula, matNorm)) {
        throw DatoInvalidoException("Formato de matricula profesional invalido.");
    }
    if (!Validaciones::esEspecialidadValida(especialidad)) {
        throw DatoInvalidoException("Especialidad medica invalida.");
    }

    if (buscarMedicoPorDni(dni) != nullptr) {
        throw ReglaNegocioException("Ya existe un medico registrado con el DNI " + dni);
    }

    // Si ese mismo DNI ya esta cargado como paciente, el nombre, apellido y edad tienen que coincidir
    Paciente* pacMismoDni = buscarPacientePorDni(dni);
    if (pacMismoDni != nullptr) {
        if (Validaciones::aMinusculasAscii(pacMismoDni->getNombre()) != Validaciones::aMinusculasAscii(nombre) ||
            Validaciones::aMinusculasAscii(pacMismoDni->getApellido()) != Validaciones::aMinusculasAscii(apellido) ||
            pacMismoDni->getEdad() != edad) {
            throw ReglaNegocioException("El DNI " + dni + " ya esta en pacientes como " +
                pacMismoDni->getApellido() + ", " + pacMismoDni->getNombre() + " (" +
                std::to_string(pacMismoDni->getEdad()) + " anos). Los datos personales deben coincidir.");
        }
    }

    for (const auto& m : medicos) {
        if (m.getMatricula() == matNorm) {
            throw ReglaNegocioException("Ya existe un medico registrado con la matricula " + matNorm);
        }
    }

    int nuevoId = obtenerSiguienteIdMedico();
    Medico nuevo(nuevoId, dni, nombre, apellido, edad, telLimpio, matNorm, especialidad, true);
    medicos.push_back(nuevo);
    guardarDatos();
}

void ClinicaServicio::modificarMedico(int id, int edad, const std::string& telefono,
                                     const std::string& matricula, const std::string& especialidad) {
    Medico* m = buscarMedicoPorId(id);
    if (!m) {
        throw EntidadNoEncontradaException("No se encontro un medico con el ID indicado.");
    }

    std::string telLimpio, matNorm;
    if (!Validaciones::esEdadValida(edad, 22, 90)) {
        throw DatoInvalidoException("La edad del medico debe estar entre 22 y 90 anos.");
    }
    if (!Validaciones::esTelefonoValido(telefono, telLimpio)) {
        throw DatoInvalidoException("Numero de telefono invalido.");
    }
    if (!Validaciones::esMatriculaValida(matricula, matNorm)) {
        throw DatoInvalidoException("Formato de matricula profesional invalido.");
    }
    if (!Validaciones::esEspecialidadValida(especialidad)) {
        throw DatoInvalidoException("Especialidad medica invalida.");
    }

    for (const auto& otro : medicos) {
        if (otro.getId() != id && otro.getMatricula() == matNorm) {
            throw ReglaNegocioException("La matricula ya pertenece a otro profesional.");
        }
    }

    m->setEdad(edad);
    m->setTelefono(telLimpio);
    m->setMatricula(matNorm);
    m->setEspecialidad(especialidad);

    // Si esa persona tambien esta como paciente, actualizamos su edad ahi tambien para no quedar desfasados
    Paciente* pacMismoDni = buscarPacientePorDni(m->getDni());
    if (pacMismoDni != nullptr) {
        pacMismoDni->setEdad(edad);
    }

    guardarDatos();
}

// =========================================================================
// PUNTO 3 - BAJA LOGICA DE MEDICO (activo = false, no borra el historial)
// =========================================================================
void ClinicaServicio::bajaLogicaMedico(int id) {
    Medico* m = buscarMedicoPorId(id);
    if (!m) {
        throw EntidadNoEncontradaException("No se encontro el medico para dar de baja.");
    }
    if (!m->isActivo()) {
        throw ReglaNegocioException("El medico ya se encuentra dado de baja.");
    }
    int pend = contarTurnosPendientesMedico(id);
    if (pend > 0) {
        throw ReglaNegocioException("No se puede dar de baja al medico porque todavia tiene " +
            std::to_string(pend) + " turno(s) PENDIENTE(S). Cancele o reprograme esos turnos primero.");
    }
    m->setActivo(false);
    guardarDatos();
}

void ClinicaServicio::reactivarMedico(int id) {
    Medico* m = buscarMedicoPorId(id);
    if (!m) {
        throw EntidadNoEncontradaException("No se encontro el medico.");
    }
    if (m->isActivo()) {
        throw ReglaNegocioException("El profesional ya se encuentra activo en el sistema.");
    }
    m->setActivo(true);
    guardarDatos();
}

Medico* ClinicaServicio::buscarMedicoPorId(int id) {
    // Usamos la misma funcion template para buscar medicos por ID
    return buscarElementoPorId(medicos, id);
}

Medico* ClinicaServicio::buscarMedicoPorDni(const std::string& dni) {
    for (auto& m : medicos) {
        if (m.getDni() == dni) return &m;
    }
    return nullptr;
}

Medico* ClinicaServicio::buscarMedicoPorMatricula(const std::string& matricula) {
    for (auto& m : medicos) {
        if (m.getMatricula() == matricula) return &m;
    }
    return nullptr;
}

const std::vector<Medico>& ClinicaServicio::getMedicos() const {
    return medicos;
}

// =========================================================================
// PUNTO 3 - ABML / CRUD DE PACIENTES (Alta, modificacion, baja logica, busqueda)
// =========================================================================
// Parte de pacientes

void ClinicaServicio::agregarPaciente(const std::string& dni, const std::string& nombre,
                                     const std::string& apellido, int edad, const std::string& telefono,
                                     const std::string& obraSocial, const std::string& numeroAfiliado) {
    std::string telLimpio;
    if (!Validaciones::esDniValido(dni)) {
        throw DatoInvalidoException("DNI invalido para alta de paciente.");
    }
    if (!Validaciones::esNombreValido(nombre) || !Validaciones::esNombreValido(apellido)) {
        throw DatoInvalidoException("Nombre o apellido del paciente contiene caracteres no permitidos.");
    }
    if (!Validaciones::esEdadValida(edad, 1, 105)) {
        throw DatoInvalidoException("La edad del paciente debe estar entre 1 y 105 anos.");
    }
    if (!Validaciones::esTelefonoValido(telefono, telLimpio)) {
        throw DatoInvalidoException("Numero de telefono invalido.");
    }
    if (!Validaciones::esObraSocialValida(obraSocial)) {
        throw DatoInvalidoException("Nombre de Obra Social invalido.");
    }
    std::string afNorm = Validaciones::aMayusculasAscii(Validaciones::normalizarEspacios(numeroAfiliado));
    bool esParticular = (Validaciones::aMinusculasAscii(obraSocial) == "particular");
    if (esParticular) {
        afNorm = "S/N";
    } else {
        if (afNorm == "S/N") {
            throw DatoInvalidoException("Un paciente con obra social (" + obraSocial + ") debe ingresar su numero de afiliado, no 'S/N'.");
        }
        if (!Validaciones::esNumeroAfiliadoValido(afNorm)) {
            throw DatoInvalidoException("Numero de afiliado invalido.");
        }
    }

    if (buscarPacientePorDni(dni) != nullptr) {
        throw ReglaNegocioException("Ya existe un paciente registrado con el DNI " + dni);
    }

    // Si ese mismo DNI ya esta cargado como medico, el nombre, apellido y edad deben coincidir
    Medico* medMismoDni = buscarMedicoPorDni(dni);
    if (medMismoDni != nullptr) {
        if (Validaciones::aMinusculasAscii(medMismoDni->getNombre()) != Validaciones::aMinusculasAscii(nombre) ||
            Validaciones::aMinusculasAscii(medMismoDni->getApellido()) != Validaciones::aMinusculasAscii(apellido) ||
            medMismoDni->getEdad() != edad) {
            throw ReglaNegocioException("El DNI " + dni + " ya esta en medicos como Dr/a. " +
                medMismoDni->getApellido() + ", " + medMismoDni->getNombre() + " (" +
                std::to_string(medMismoDni->getEdad()) + " anos). Los datos personales deben coincidir.");
        }
    }

    int nuevoId = obtenerSiguienteIdPaciente();
    Paciente nuevo(nuevoId, dni, nombre, apellido, edad, telLimpio, obraSocial, afNorm, true);
    pacientes.push_back(nuevo);
    guardarDatos();
}

void ClinicaServicio::modificarPaciente(int id, int edad, const std::string& telefono,
                                       const std::string& obraSocial, const std::string& numeroAfiliado) {
    Paciente* p = buscarPacientePorId(id);
    if (!p) {
        throw EntidadNoEncontradaException("No se encontro el paciente especificado.");
    }

    std::string telLimpio;
    if (!Validaciones::esEdadValida(edad, 1, 105)) {
        throw DatoInvalidoException("La edad del paciente debe estar entre 1 y 105 anos.");
    }
    if (!Validaciones::esTelefonoValido(telefono, telLimpio)) {
        throw DatoInvalidoException("Numero de telefono invalido.");
    }
    if (!Validaciones::esObraSocialValida(obraSocial)) {
        throw DatoInvalidoException("Nombre de Obra Social invalido.");
    }
    std::string afNorm = Validaciones::aMayusculasAscii(Validaciones::normalizarEspacios(numeroAfiliado));
    bool esParticular = (Validaciones::aMinusculasAscii(obraSocial) == "particular");
    if (esParticular) {
        afNorm = "S/N";
    } else {
        if (afNorm == "S/N") {
            throw DatoInvalidoException("Un paciente con obra social (" + obraSocial + ") debe ingresar su numero de afiliado, no 'S/N'.");
        }
        if (!Validaciones::esNumeroAfiliadoValido(afNorm)) {
            throw DatoInvalidoException("Numero de afiliado invalido.");
        }
    }

    // Si tambien es medico, controlamos que la edad siga siendo valida para un profesional y la sincronizamos
    Medico* medMismoDni = buscarMedicoPorDni(p->getDni());
    if (medMismoDni != nullptr) {
        if (!Validaciones::esEdadValida(edad, 22, 90)) {
            throw ReglaNegocioException("Esta persona tambien es medico registrado (DNI " + p->getDni() +
                "): su edad debe mantenerse entre 22 y 90 anos.");
        }
        medMismoDni->setEdad(edad);
    }

    p->setEdad(edad);
    p->setTelefono(telLimpio);
    p->setObraSocial(obraSocial);
    p->setNumeroAfiliado(afNorm);
    guardarDatos();
}

// =========================================================================
// PUNTO 3 - BAJA LOGICA DE PACIENTE (activo = false, no borra el historial)
// =========================================================================
void ClinicaServicio::bajaLogicaPaciente(int id) {
    Paciente* p = buscarPacientePorId(id);
    if (!p) {
        throw EntidadNoEncontradaException("No se encontro el paciente para dar de baja.");
    }
    if (!p->isActivo()) {
        throw ReglaNegocioException("El paciente ya se encuentra dado de baja.");
    }
    int pend = contarTurnosPendientesPaciente(id);
    if (pend > 0) {
        throw ReglaNegocioException("No se puede dar de baja al paciente porque tiene " +
            std::to_string(pend) + " turno(s) PENDIENTE(S). Cancele esos turnos primero.");
    }
    p->setActivo(false);
    guardarDatos();
}

void ClinicaServicio::reactivarPaciente(int id) {
    Paciente* p = buscarPacientePorId(id);
    if (!p) {
        throw EntidadNoEncontradaException("No se encontro el paciente.");
    }
    if (p->isActivo()) {
        throw ReglaNegocioException("El paciente ya se encuentra activo en el sistema.");
    }
    p->setActivo(true);
    guardarDatos();
}

Paciente* ClinicaServicio::buscarPacientePorId(int id) {
    // Usamos la misma funcion template para buscar pacientes por ID
    return buscarElementoPorId(pacientes, id);
}

Paciente* ClinicaServicio::buscarPacientePorDni(const std::string& dni) {
    for (auto& p : pacientes) {
        if (p.getDni() == dni) return &p;
    }
    return nullptr;
}

const std::vector<Paciente>& ClinicaServicio::getPacientes() const {
    return pacientes;
}

// =========================================================================
// PUNTO 4 - ASIGNACION DE TURNOS CON REGLAS DE NEGOCIO (+ PUNTO 6 EXCEPCIONES)
// (Sin solapamientos, sin fechas pasadas, validar entidades, cancelar, reprogramar)
// =========================================================================
// Parte de turnos

int ClinicaServicio::asignarTurno(int idMedico, int idPaciente, const std::string& fecha,
                                 const std::string& hora, const std::string& motivo) {
    if (!Validaciones::esFechaCadenaValida(fecha)) {
        throw DatoInvalidoException("La fecha ingresada no es valida.");
    }
    if (!Validaciones::esHoraCadenaValida(hora)) {
        throw DatoInvalidoException("El horario ingresado esta fuera del rango clinico (08:00 a 20:00).");
    }
    if (!Validaciones::esFechaHoraNoPasada(fecha, hora)) {
        throw ReglaNegocioException("No se pueden asignar turnos en fechas u horarios que ya pasaron.");
    }
    if (!Validaciones::esMotivoValido(motivo)) {
        throw DatoInvalidoException("El motivo de consulta contiene caracteres no permitidos.");
    }

    Medico* med = buscarMedicoPorId(idMedico);
    if (!med) {
        throw EntidadNoEncontradaException("El medico con ID " + std::to_string(idMedico) + " no existe.");
    }
    if (!med->isActivo()) {
        throw ReglaNegocioException("El medico seleccionado esta de baja logica. No puede recibir turnos.");
    }

    Paciente* pac = buscarPacientePorId(idPaciente);
    if (!pac) {
        throw EntidadNoEncontradaException("El paciente con ID " + std::to_string(idPaciente) + " no existe.");
    }
    if (!pac->isActivo()) {
        throw ReglaNegocioException("El paciente seleccionado esta de baja logica.");
    }

    // Un medico no puede sacarse turno para atenderse a si mismo
    if (med->getDni() == pac->getDni()) {
        throw ReglaNegocioException("Un profesional no puede asignarse un turno para atenderse a si mismo.");
    }

    // Revisamos que la edad del paciente tenga sentido con la especialidad elegida (ej: Pediatria / Geriatria)
    std::string errorEdadEsp;
    if (!esEdadCompatibleConEspecialidad(pac->getEdad(), med->getEspecialidad(), errorEdadEsp)) {
        throw ReglaNegocioException(errorEdadEsp);
    }

    for (const auto& t : turnos) {
        if (t.getIdMedico() == idMedico && t.getFecha() == fecha && t.getHora() == hora && t.getEstado() != "CANCELADO") {
            throw TurnoOcupadoException("El Dr/a. " + med->getApellido() + " ya tiene un turno reservado el " + fecha + " a las " + hora);
        }
    }

    for (const auto& t : turnos) {
        if (t.getIdPaciente() == idPaciente && t.getFecha() == fecha && t.getHora() == hora && t.getEstado() != "CANCELADO") {
            throw TurnoOcupadoException("El paciente " + pac->getApellido() + " ya tiene un turno programado en esa misma fecha y hora.");
        }
    }

    int idNuevoTurno = obtenerSiguienteIdTurno();
    Turno nuevo(idNuevoTurno, idMedico, idPaciente, fecha, hora, motivo, "PENDIENTE");
    turnos.push_back(nuevo);
    sincronizarArbol();
    guardarDatos();

    return idNuevoTurno;
}

void ClinicaServicio::cancelarTurno(int idTurno) {
    Turno* t = buscarTurnoPorId(idTurno);
    if (!t) {
        throw EntidadNoEncontradaException("No se encontro un turno con el ID " + std::to_string(idTurno));
    }
    if (t->getEstado() == "CANCELADO") {
        throw ReglaNegocioException("El turno ya se encuentra cancelado.");
    }
    if (t->getEstado() == "ATENDIDO") {
        throw ReglaNegocioException("No se puede cancelar una consulta que ya fue marcada como ATENDIDA.");
    }

    t->setEstado("CANCELADO");
    sincronizarArbol();
    guardarDatos();
}

void ClinicaServicio::reprogramarTurno(int idTurno, const std::string& nuevaFecha, const std::string& nuevaHora) {
    if (!Validaciones::esFechaCadenaValida(nuevaFecha)) {
        throw DatoInvalidoException("La nueva fecha ingresada no es valida.");
    }
    if (!Validaciones::esHoraCadenaValida(nuevaHora)) {
        throw DatoInvalidoException("El nuevo horario ingresado esta fuera del rango clinico.");
    }
    if (!Validaciones::esFechaHoraNoPasada(nuevaFecha, nuevaHora)) {
        throw ReglaNegocioException("No se puede reprogramar un turno a una fecha u horario que ya paso.");
    }

    Turno* t = buscarTurnoPorId(idTurno);
    if (!t) {
        throw EntidadNoEncontradaException("No se encontro el turno a reprogramar.");
    }
    if (t->getEstado() == "CANCELADO") {
        throw ReglaNegocioException("No se puede reprogramar un turno cancelado. Asigne un nuevo turno.");
    }
    if (t->getEstado() == "ATENDIDO") {
        throw ReglaNegocioException("No se puede reprogramar un turno que ya fue atendido.");
    }
    if (t->getFecha() == nuevaFecha && t->getHora() == nuevaHora) {
        throw ReglaNegocioException("La nueva fecha y hora coinciden con el horario actual del turno.");
    }

    Medico* med = buscarMedicoPorId(t->getIdMedico());
    if (!med || !med->isActivo()) {
        throw ReglaNegocioException("No se puede reprogramar: el medico asignado esta dado de baja.");
    }
    Paciente* pac = buscarPacientePorId(t->getIdPaciente());
    if (!pac || !pac->isActivo()) {
        throw ReglaNegocioException("No se puede reprogramar: el paciente del turno esta dado de baja.");
    }

    for (const auto& otro : turnos) {
        if (otro.getIdTurno() != idTurno &&
            otro.getIdMedico() == t->getIdMedico() &&
            otro.getFecha() == nuevaFecha &&
            otro.getHora() == nuevaHora &&
            otro.getEstado() != "CANCELADO") {
            throw TurnoOcupadoException("El medico ya tiene un turno asignado para la nueva fecha y hora.");
        }
    }

    for (const auto& otro : turnos) {
        if (otro.getIdTurno() != idTurno &&
            otro.getIdPaciente() == t->getIdPaciente() &&
            otro.getFecha() == nuevaFecha &&
            otro.getHora() == nuevaHora &&
            otro.getEstado() != "CANCELADO") {
            throw TurnoOcupadoException("El paciente ya posee otro turno en ese horario.");
        }
    }

    t->setFecha(nuevaFecha);
    t->setHora(nuevaHora);
    t->setEstado("PENDIENTE");

    sincronizarArbol();
    guardarDatos();
}

void ClinicaServicio::cambiarEstadoTurno(int idTurno, const std::string& nuevoEstado) {
    if (nuevoEstado != "PENDIENTE" && nuevoEstado != "ATENDIDO" && nuevoEstado != "CANCELADO") {
        throw DatoInvalidoException("Estado de turno invalido.");
    }
    Turno* t = buscarTurnoPorId(idTurno);
    if (!t) {
        throw EntidadNoEncontradaException("No se encontro el turno solicitado.");
    }
    if (t->getEstado() == "ATENDIDO") {
        throw ReglaNegocioException("Un turno ya ATENDIDO es definitivo y no puede cambiar de estado.");
    }
    if (t->getEstado() == "CANCELADO") {
        throw ReglaNegocioException("Un turno CANCELADO no puede reactivarse para evitar choques de agenda. Asigne un nuevo turno.");
    }
    t->setEstado(nuevoEstado);
    sincronizarArbol();
    guardarDatos();
}

Turno* ClinicaServicio::buscarTurnoPorId(int idTurno) {
    for (auto& t : turnos) {
        if (t.getIdTurno() == idTurno) return &t;
    }
    return nullptr;
}

bool ClinicaServicio::estaMedicoOcupado(int idMedico, const std::string& fecha, const std::string& hora, int excluirIdTurno) const {
    for (const auto& t : turnos) {
        if (t.getIdTurno() != excluirIdTurno &&
            t.getIdMedico() == idMedico &&
            t.getFecha() == fecha &&
            t.getHora() == hora &&
            t.getEstado() != "CANCELADO") {
            return true;
        }
    }
    return false;
}

bool ClinicaServicio::estaPacienteOcupado(int idPaciente, const std::string& fecha, const std::string& hora, int excluirIdTurno) const {
    for (const auto& t : turnos) {
        if (t.getIdTurno() != excluirIdTurno &&
            t.getIdPaciente() == idPaciente &&
            t.getFecha() == fecha &&
            t.getHora() == hora &&
            t.getEstado() != "CANCELADO") {
            return true;
        }
    }
    return false;
}

bool ClinicaServicio::esEdadCompatibleConEspecialidad(int edad, const std::string& especialidad, std::string& mensajeError) const {
    std::string espMin = Validaciones::aMinusculasAscii(especialidad);
    if (espMin.find("pediatr") != std::string::npos && edad > 18) {
        mensajeError = "La especialidad Pediatria atiende unicamente a pacientes de hasta 18 anos (el paciente tiene " +
                       std::to_string(edad) + " anos).";
        return false;
    }
    if ((espMin.find("geriatr") != std::string::npos || espMin.find("geront") != std::string::npos) && edad < 60) {
        mensajeError = "La especialidad Geriatria atiende unicamente a pacientes de 60 anos o mas (el paciente tiene " +
                       std::to_string(edad) + " anos).";
        return false;
    }
    return true;
}

int ClinicaServicio::contarTurnosPendientesMedico(int idMedico) const {
    int cant = 0;
    for (const auto& t : turnos) {
        if (t.getIdMedico() == idMedico && t.getEstado() == "PENDIENTE") {
            cant++;
        }
    }
    return cant;
}

int ClinicaServicio::contarTurnosPendientesPaciente(int idPaciente) const {
    int cant = 0;
    for (const auto& t : turnos) {
        if (t.getIdPaciente() == idPaciente && t.getEstado() == "PENDIENTE") {
            cant++;
        }
    }
    return cant;
}

std::vector<std::string> ClinicaServicio::obtenerEspecialidadesDisponibles() const {
    std::set<std::string> conjunto;
    for (const auto& m : medicos) {
        if (m.isActivo() && !m.getEspecialidad().empty()) {
            conjunto.insert(m.getEspecialidad());
        }
    }
    return std::vector<std::string>(conjunto.begin(), conjunto.end());
}

std::vector<Medico> ClinicaServicio::obtenerMedicosPorEspecialidad(const std::string& especialidad) const {
    std::vector<Medico> lista;
    for (const auto& m : medicos) {
        if (m.isActivo()) {
            if (especialidad.empty() || m.getEspecialidad() == especialidad) {
                lista.push_back(m);
            }
        }
    }
    return lista;
}

std::vector<Turno> ClinicaServicio::obtenerTurnosCronologicos() const {
    return arbolTurnos.obtenerInorden();
}

void ClinicaServicio::mostrarEstructuraArbol() const {
    arbolTurnos.imprimirGrafico();
}

int ClinicaServicio::getAlturaArbol() const {
    return arbolTurnos.getAltura();
}

void ClinicaServicio::imprimirTicket(int idTurno) {
    Turno* t = buscarTurnoPorId(idTurno);
    if (!t) {
        throw EntidadNoEncontradaException("Turno no encontrado para emitir comprobante.");
    }
    Medico* m = buscarMedicoPorId(t->getIdMedico());
    Paciente* p = buscarPacientePorId(t->getIdPaciente());

    if (!m || !p) {
        throw ReglaNegocioException("No se pueden recuperar los datos del medico o paciente asociados al turno.");
    }

    generarComprobanteTurno(*t, *m, *p);
}

// =========================================================================
// OPCIONAL 4 - REPORTES Y ESTADISTICAS (Por fecha, medico, paciente y txt)
// =========================================================================
// Parte de reportes y estadisticas

std::vector<Turno> ClinicaServicio::filtrarTurnosPorFecha(const std::string& fecha) const {
    std::vector<Turno> lista;
    auto ordenados = arbolTurnos.obtenerInorden();
    for (const auto& t : ordenados) {
        if (t.getFecha() == fecha) {
            lista.push_back(t);
        }
    }
    return lista;
}

std::vector<Turno> ClinicaServicio::filtrarTurnosPorMedico(int idMedico) const {
    std::vector<Turno> lista;
    auto ordenados = arbolTurnos.obtenerInorden();
    for (const auto& t : ordenados) {
        if (t.getIdMedico() == idMedico) {
            lista.push_back(t);
        }
    }
    return lista;
}

std::vector<Turno> ClinicaServicio::filtrarTurnosPorPaciente(int idPaciente) const {
    std::vector<Turno> lista;
    auto ordenados = arbolTurnos.obtenerInorden();
    for (const auto& t : ordenados) {
        if (t.getIdPaciente() == idPaciente) {
            lista.push_back(t);
        }
    }
    return lista;
}

void ClinicaServicio::obtenerEstadisticas(int& totalTurnos, int& pendientes, int& atendidos, int& cancelados) const {
    totalTurnos = static_cast<int>(turnos.size());
    pendientes = 0;
    atendidos = 0;
    cancelados = 0;

    for (const auto& t : turnos) {
        if (t.getEstado() == "PENDIENTE") pendientes++;
        else if (t.getEstado() == "ATENDIDO") atendidos++;
        else if (t.getEstado() == "CANCELADO") cancelados++;
    }
}

static bool compararCantidadDesc(const std::pair<std::string, int>& a,
                                 const std::pair<std::string, int>& b) {
    return a.second > b.second;
}

std::vector<std::pair<std::string, int>> ClinicaServicio::obtenerTurnosPorEspecialidad() const {
    std::map<std::string, int> conteo;
    for (const auto& t : turnos) {
        std::string esp = "Sin asignar";
        for (const auto& m : medicos) {
            if (m.getId() == t.getIdMedico()) {
                esp = m.getEspecialidad();
                break;
            }
        }
        conteo[esp]++;
    }
    std::vector<std::pair<std::string, int>> res(conteo.begin(), conteo.end());
    std::sort(res.begin(), res.end(), compararCantidadDesc);
    return res;
}

void ClinicaServicio::exportarReporteTexto(const std::string& nombreArchivo, const std::string& contenido) const {
    std::string ruta = "data/" + nombreArchivo;
    std::ofstream salida(ruta);
    if (!salida.is_open()) {
        throw ArchivoException("No se pudo exportar el reporte en " + ruta);
    }
    salida << contenido;
    salida.close();
}
