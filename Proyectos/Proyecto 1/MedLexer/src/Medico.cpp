#include "Medico.h"
#include <sstream>

Medico::Medico() : nombre(""), especialidad(""), codigo("") {
}

Medico::Medico(const std::string& nombre, const std::string& especialidad, const std::string& codigo)
    : nombre(nombre), especialidad(especialidad), codigo(codigo) {
}

void Medico::setNombre(const std::string& nombre) {
    this->nombre = nombre;
}

void Medico::setEspecialidad(const std::string& especialidad) {
    this->especialidad = especialidad;
}

void Medico::setCodigo(const std::string& codigo) {
    this->codigo = codigo;
}

std::string Medico::getNombre() const {
    return nombre;
}

std::string Medico::getEspecialidad() const {
    return especialidad;
}

std::string Medico::getCodigo() const {
    return codigo;
}

std::string Medico::toString() const {
    std::stringstream ss;
    ss << "Medico[nombre=" << nombre
       << ", especialidad=" << especialidad
       << ", codigo=" << codigo
       << "]";
    return ss.str();
}