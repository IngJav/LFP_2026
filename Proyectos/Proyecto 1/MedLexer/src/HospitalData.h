#ifndef HOSPITALDATA_H
#define HOSPITALDATA_H

#include <string>
#include <vector>
#include "Paciente.h"
#include "Medico.h"
#include "Cita.h"
#include "Diagnostico.h"

class HospitalData {
private:
    std::string nombreHospital;
    std::vector<Paciente> pacientes;
    std::vector<Medico> medicos;
    std::vector<Cita> citas;
    std::vector<Diagnostico> diagnosticos;

public:
    HospitalData();

    // Hospital
    void setNombreHospital(const std::string& nombreHospital);
    std::string getNombreHospital() const;

    // Agregar datos
    void agregarPaciente(const Paciente& paciente);
    void agregarMedico(const Medico& medico);
    void agregarCita(const Cita& cita);
    void agregarDiagnostico(const Diagnostico& diagnostico);

    // Obtener listas
    const std::vector<Paciente>& getPacientes() const;
    const std::vector<Medico>& getMedicos() const;
    const std::vector<Cita>& getCitas() const;
    const std::vector<Diagnostico>& getDiagnosticos() const;

    // Búsquedas
    bool existePaciente(const std::string& nombre) const;
    bool existeMedicoPorCodigo(const std::string& codigo) const;

    Paciente* buscarPacientePorNombre(const std::string& nombre);
    Medico* buscarMedicoPorCodigo(const std::string& codigo);

    const Paciente* buscarPacientePorNombre(const std::string& nombre) const;
    const Medico* buscarMedicoPorCodigo(const std::string& codigo) const;

    // Resumen
    std::string generarResumen() const;

    // Utilidad
    void limpiar();
};

#endif