#include "Cita.h"
#include <sstream>

Cita::Cita() : paciente(""), medico(""), fecha(""), hora("") {
}

Cita::Cita(const std::string& paciente, const std::string& medico, const std::string& fecha, const std::string& hora)
    : paciente(paciente), medico(medico), fecha(fecha), hora(hora) {
}

void Cita::setPaciente(const std::string& paciente) {
    this->paciente = paciente;
}

void Cita::setMedico(const std::string& medico) {
    this->medico = medico;
}

void Cita::setFecha(const std::string& fecha) {
    this->fecha = fecha;
}

void Cita::setHora(const std::string& hora) {
    this->hora = hora;
}

std::string Cita::getPaciente() const {
    return paciente;
}

std::string Cita::getMedico() const {
    return medico;
}

std::string Cita::getFecha() const {
    return fecha;
}

std::string Cita::getHora() const {
    return hora;
}

std::string Cita::toString() const {
    std::stringstream ss;
    ss << "Cita[paciente=" << paciente
       << ", medico=" << medico
       << ", fecha=" << fecha
       << ", hora=" << hora
       << "]";
    return ss.str();
}