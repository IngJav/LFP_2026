#ifndef CITA_H
#define CITA_H

#include <string>

class Cita {
private:
    std::string paciente;
    std::string medico;
    std::string fecha;
    std::string hora;

public:
    Cita();
    Cita(const std::string& paciente, const std::string& medico, const std::string& fecha, const std::string& hora);

    void setPaciente(const std::string& paciente);
    void setMedico(const std::string& medico);
    void setFecha(const std::string& fecha);
    void setHora(const std::string& hora);

    std::string getPaciente() const;
    std::string getMedico() const;
    std::string getFecha() const;
    std::string getHora() const;

    std::string toString() const;
};

#endif