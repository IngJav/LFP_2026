#include "HospitalData.h"
#include <sstream>

HospitalData::HospitalData() : nombreHospital("") {
}

// Hospital
void HospitalData::setNombreHospital(const std::string& nombreHospital) {
    this->nombreHospital = nombreHospital;
}

std::string HospitalData::getNombreHospital() const {
    return nombreHospital;
}

// Agregar datos
void HospitalData::agregarPaciente(const Paciente& paciente) {
    pacientes.push_back(paciente);
}

void HospitalData::agregarMedico(const Medico& medico) {
    medicos.push_back(medico);
}

void HospitalData::agregarCita(const Cita& cita) {
    citas.push_back(cita);
}

void HospitalData::agregarDiagnostico(const Diagnostico& diagnostico) {
    diagnosticos.push_back(diagnostico);
}

// Obtener listas
const std::vector<Paciente>& HospitalData::getPacientes() const {
    return pacientes;
}

const std::vector<Medico>& HospitalData::getMedicos() const {
    return medicos;
}

const std::vector<Cita>& HospitalData::getCitas() const {
    return citas;
}

const std::vector<Diagnostico>& HospitalData::getDiagnosticos() const {
    return diagnosticos;
}

// Búsquedas
bool HospitalData::existePaciente(const std::string& nombre) const {
    for (const auto& paciente : pacientes) {
        if (paciente.getNombre() == nombre) {
            return true;
        }
    }
    return false;
}

bool HospitalData::existeMedicoPorCodigo(const std::string& codigo) const {
    for (const auto& medico : medicos) {
        if (medico.getCodigo() == codigo) {
            return true;
        }
    }
    return false;
}

Paciente* HospitalData::buscarPacientePorNombre(const std::string& nombre) {
    for (auto& paciente : pacientes) {
        if (paciente.getNombre() == nombre) {
            return &paciente;
        }
    }
    return nullptr;
}

Medico* HospitalData::buscarMedicoPorCodigo(const std::string& codigo) {
    for (auto& medico : medicos) {
        if (medico.getCodigo() == codigo) {
            return &medico;
        }
    }
    return nullptr;
}

const Paciente* HospitalData::buscarPacientePorNombre(const std::string& nombre) const {
    for (const auto& paciente : pacientes) {
        if (paciente.getNombre() == nombre) {
            return &paciente;
        }
    }
    return nullptr;
}

const Medico* HospitalData::buscarMedicoPorCodigo(const std::string& codigo) const {
    for (const auto& medico : medicos) {
        if (medico.getCodigo() == codigo) {
            return &medico;
        }
    }
    return nullptr;
}

// Resumen
std::string HospitalData::generarResumen() const {
    std::stringstream ss;

    ss << "===== RESUMEN DEL HOSPITAL =====\n";
    ss << "Nombre del hospital: " << nombreHospital << "\n";
    ss << "Pacientes: " << pacientes.size() << "\n";
    ss << "Medicos: " << medicos.size() << "\n";
    ss << "Citas: " << citas.size() << "\n";
    ss << "Diagnosticos: " << diagnosticos.size() << "\n";

    return ss.str();
}

// Utilidad
void HospitalData::limpiar() {
    nombreHospital.clear();
    pacientes.clear();
    medicos.clear();
    citas.clear();
    diagnosticos.clear();
}