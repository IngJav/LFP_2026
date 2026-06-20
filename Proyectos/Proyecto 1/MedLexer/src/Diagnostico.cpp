#include "Diagnostico.h"
#include <sstream>

Diagnostico::Diagnostico() : paciente(""), enfermedad(""), medicamento(""), dosis("") {
}

Diagnostico::Diagnostico(const std::string& paciente, const std::string& enfermedad, const std::string& medicamento, const std::string& dosis)
    : paciente(paciente), enfermedad(enfermedad), medicamento(medicamento), dosis(dosis) {
}

void Diagnostico::setPaciente(const std::string& paciente) {
    this->paciente = paciente;
}

void Diagnostico::setEnfermedad(const std::string& enfermedad) {
    this->enfermedad = enfermedad;
}

void Diagnostico::setMedicamento(const std::string& medicamento) {
    this->medicamento = medicamento;
}

void Diagnostico::setDosis(const std::string& dosis) {
    this->dosis = dosis;
}

std::string Diagnostico::getPaciente() const {
    return paciente;
}

std::string Diagnostico::getEnfermedad() const {
    return enfermedad;
}

std::string Diagnostico::getMedicamento() const {
    return medicamento;
}

std::string Diagnostico::getDosis() const {
    return dosis;
}

std::string Diagnostico::toString() const {
    std::stringstream ss;
    ss << "Diagnostico[paciente=" << paciente
        << ", enfermedad=" << enfermedad
        << ", medicamento=" << medicamento
        << ", dosis=" << dosis
        << "]";
    return ss.str();
}