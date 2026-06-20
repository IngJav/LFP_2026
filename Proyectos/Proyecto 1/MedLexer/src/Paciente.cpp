#include "Paciente.h"
#include <sstream>

Paciente::Paciente() : nombre(""), edad(0), tipoSangre(""), habitacion(0) {
}

Paciente::Paciente(const std::string& nombre, int edad, const std::string& tipoSangre, int habitacion)
    : nombre(nombre), edad(edad), tipoSangre(tipoSangre), habitacion(habitacion) {
}

void Paciente::setNombre(const std::string& nombre) {
    this->nombre = nombre;
}

void Paciente::setEdad(int edad) {
    this->edad = edad;
}

void Paciente::setTipoSangre(const std::string& tipoSangre) {
    this->tipoSangre = tipoSangre;
}

void Paciente::setHabitacion(int habitacion) {
    this->habitacion = habitacion;
}

std::string Paciente::getNombre() const {
    return nombre;
}

int Paciente::getEdad() const {
    return edad;
}

std::string Paciente::getTipoSangre() const {
    return tipoSangre;
}

int Paciente::getHabitacion() const {
    return habitacion;
}


std::string Paciente::toString() const {
    std::stringstream ss;
    ss << "Paciente[nombre=" << nombre
       << ", edad=" << edad
       << ", tipoSangre=" << tipoSangre
       << ", habitacion=" << habitacion
       << "]";
    return ss.str();
}