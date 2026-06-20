#ifndef MEDICO_H
#define MEDICO_H

#include <string>

class Medico {
private:
    std::string nombre;
    std::string especialidad;
    std::string codigo;

public:
    Medico();
    Medico(const std::string& nombre, const std::string& especialidad, const std::string& codigo);

    void setNombre(const std::string& nombre);
    void setEspecialidad(const std::string& especialidad);
    void setCodigo(const std::string& codigo);

    std::string getNombre() const;
    std::string getEspecialidad() const;
    std::string getCodigo() const;

    std::string toString() const;
};

#endif