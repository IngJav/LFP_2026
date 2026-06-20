#ifndef PACIENTE_H
#define PACIENTE_H

#include <string>

class Paciente {
private:
    std::string nombre;
    int edad;
    std::string tipoSangre;
    int habitacion;
public:
    Paciente();
    Paciente(const std::string& nombre, int edad, const std::string& tipoSangre, int habitacion);

    void setNombre(const std::string& nombre);
    void setEdad(int edad);
    void setTipoSangre(const std::string& tipoSangre);
    void setHabitacion(int habitacion);

    std::string getNombre() const;
    int getEdad() const;
    std::string getTipoSangre() const;
    int getHabitacion() const;

    std::string toString() const;
};

#endif