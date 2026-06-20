#ifndef DIAGNOSTICO_H
#define DIAGNOSTICO_H

#include <string>

class Diagnostico {
private:
    std::string paciente;
    std::string enfermedad;
    std::string medicamento;
    std::string dosis;

public:
    Diagnostico();
    Diagnostico(const std::string& paciente, const std::string& enfermedad, const std::string& medicamento, const std::string& dosis);

    void setPaciente(const std::string& paciente);
    void setEnfermedad(const std::string& enfermedad);
    void setMedicamento(const std::string& medicamento);
    void setDosis(const std::string& dosis);

    std::string getPaciente() const;
    std::string getEnfermedad() const;
    std::string getMedicamento() const;
    std::string getDosis() const;

    std::string toString() const;
};

#endif