#ifndef REPORTEGENERADO_H
#define REPORTEGENERADO_H

#include <string>
#include <vector>
#include "Token.h"
#include "ErrorManager.h"
#include "HospitalData.h"

class ReportGenerator {
private:
    std::string escaparHTML(const std::string& texto) const;
    std::string estiloBaseHTML(const std::string& titulo) const;

    std::string claseEstadoPaciente(const std::string& estado) const;
    std::string claseNivelCarga(const std::string& nivel) const;
    std::string claseEstadoAgenda(const std::string& estado) const;
    std::string claseBarraPorcentaje(double porcentaje) const;

public:
    void generarReporteTokens(const std::vector<Token>& tokens, const std::string& ruta = "reporte_tokens.html");
    void generarReporteErrores(const std::vector<LexicalError>& errores, const std::string& ruta = "reporte_errores.html");

    void generarReportePacientes(const HospitalData& hospital, const std::string& ruta = "reporte_pacientes.html");
    void generarReporteMedicos(const HospitalData& hospital, const std::string& ruta = "reporte_medicos.html");
    void generarReporteAgenda(const HospitalData& hospital, const std::string& ruta = "reporte_agenda.html");
    void generarReporteEstadistico(const HospitalData& hospital, const std::string& ruta = "reporte_estadistico.html");

    void generarDotHospital(const HospitalData& hospital, const std::string& ruta = "hospital.dot");
};

#endif