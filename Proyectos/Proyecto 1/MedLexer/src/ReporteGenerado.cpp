#include "ReporteGenerado.h"
#include <fstream>
#include <sstream>
#include <map>
#include <set>
#include <algorithm>

using namespace std;

string ReportGenerator::escaparHTML(const string& texto) const {
    string salida;
    for (char c : texto) {
        switch (c) {
        case '&': salida += "&amp;"; break;
        case '<': salida += "&lt;"; break;
        case '>': salida += "&gt;"; break;
        case '"': salida += "&quot;"; break;
        default: salida += c; break;
        }
    }
    return salida;
}

string ReportGenerator::estiloBaseHTML(const string& titulo) const {
    ostringstream html;
    html << "<!DOCTYPE html><html><head><meta charset='UTF-8'>";
    html << "<title>" << escaparHTML(titulo) << "</title>";
    html << "<style>";
    html << "body{font-family:Arial,sans-serif;margin:30px;background:#f7f9fc;color:#1f2937;}";
    html << "h1,h2{color:#0f172a;}";
    html << "table{border-collapse:collapse;width:100%;background:white;margin-top:16px;}";
    html << "th,td{border:1px solid #cbd5e1;padding:10px;text-align:left;vertical-align:top;}";
    html << "th{background:#e2e8f0;}";
    html << "tr:nth-child(even){background:#f8fafc;}";

    html << ".critico{background:#dc2626 !important;color:white !important;font-weight:bold;}";
    html << ".error{background:#fef3c7;font-weight:bold;}";
    html << ".ok{background:#dcfce7;font-weight:bold;}";
    html << ".warn{background:#fed7aa;font-weight:bold;}";
    html << ".info{background:#dbeafe;font-weight:bold;}";

    html << ".estado-activo{background:#16a34a;color:white;font-weight:bold;text-align:center;}";
    html << ".estado-sin-diag{background:#f97316;color:white;font-weight:bold;text-align:center;}";
    html << ".estado-critico{background:#dc2626;color:white;font-weight:bold;text-align:center;}";

    html << ".carga-baja{background:#2563eb;color:white;font-weight:bold;text-align:center;}";
    html << ".carga-normal{background:#16a34a;color:white;font-weight:bold;text-align:center;}";
    html << ".carga-alta{background:#f97316;color:white;font-weight:bold;text-align:center;}";
    html << ".carga-saturada{background:#dc2626;color:white;font-weight:bold;text-align:center;}";

    html << ".agenda-confirmada{background:#16a34a;color:white;font-weight:bold;text-align:center;}";
    html << ".agenda-pendiente{background:#f97316;color:white;font-weight:bold;text-align:center;}";
    html << ".agenda-conflicto{background:#dc2626;color:white;font-weight:bold;text-align:center;}";

    html << ".fila-conflicto td{background:#fecaca !important;}";
    html << ".fila-conflicto td.estado-celda{background:#dc2626 !important;color:white !important;font-weight:bold;}";

    html << ".card{background:white;border:1px solid #cbd5e1;border-radius:10px;padding:16px;margin:12px 0;}";
    html << ".grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(220px,1fr));gap:16px;}";
    html << ".metric{background:white;border:1px solid #cbd5e1;border-radius:10px;padding:18px;}";
    html << ".metric h3{margin:0 0 8px 0;font-size:16px;}";
    html << ".metric p{margin:0;font-size:28px;font-weight:bold;}";

    html << ".barra{font-family:monospace;font-weight:bold;}";
    html << ".barra-normal{color:#2563eb;}";
    html << ".barra-critica{color:#dc2626;}";

    html << "</style></head><body>";
    html << "<h1>" << escaparHTML(titulo) << "</h1>";
    return html.str();
}

string ReportGenerator::claseEstadoPaciente(const string& estado) const {
    if (estado == "ACTIVO") return "estado-activo";
    if (estado == "SIN DIAG.") return "estado-sin-diag";
    return "estado-critico";
}

string ReportGenerator::claseNivelCarga(const string& nivel) const {
    if (nivel == "BAJA") return "carga-baja";
    if (nivel == "NORMAL") return "carga-normal";
    if (nivel == "ALTA") return "carga-alta";
    return "carga-saturada";
}

string ReportGenerator::claseEstadoAgenda(const string& estado) const {
    if (estado == "CONFIRMADA") return "agenda-confirmada";
    if (estado == "PENDIENTE") return "agenda-pendiente";
    return "agenda-conflicto";
}

string ReportGenerator::claseBarraPorcentaje(double porcentaje) const {
    return (porcentaje > 80.0) ? "barra barra-critica" : "barra barra-normal";
}

// REPORTES LEXICOS

void ReportGenerator::generarReporteTokens(const vector<Token>& tokens, const string& ruta) {
    ofstream file(ruta);
    if (!file.is_open()) return;

    file << estiloBaseHTML("Tabla de Tokens");
    file << "<table>";
    file << "<tr><th>#</th><th>Lexema</th><th>Tipo</th><th>Línea</th><th>Columna</th></tr>";

    for (size_t i = 0; i < tokens.size(); i++) {
        file << "<tr>";
        file << "<td>" << (i + 1) << "</td>";
        file << "<td>" << escaparHTML(tokens[i].lexema) << "</td>";
        file << "<td>" << escaparHTML(tokenTypeToString(tokens[i].tipo)) << "</td>";
        file << "<td>" << tokens[i].linea << "</td>";
        file << "<td>" << tokens[i].columna << "</td>";
        file << "</tr>";
    }

    file << "</table></body></html>";
}

void ReportGenerator::generarReporteErrores(const vector<LexicalError>& errores, const string& ruta) {
    ofstream file(ruta);
    if (!file.is_open()) return;

    file << estiloBaseHTML("Tabla de Errores");
    file << "<table>";
    file << "<tr><th>#</th><th>Lexema</th><th>Tipo de Error</th><th>Descripción</th><th>Línea</th><th>Columna</th><th>Gravedad</th></tr>";

    for (const auto& e : errores) {
        string clase = (e.gravedad == "CRITICO") ? "critico" : "error";
        file << "<tr class='" << clase << "'>";
        file << "<td>" << e.numero << "</td>";
        file << "<td>" << escaparHTML(e.lexema) << "</td>";
        file << "<td>" << escaparHTML(e.tipo) << "</td>";
        file << "<td>" << escaparHTML(e.descripcion) << "</td>";
        file << "<td>" << e.linea << "</td>";
        file << "<td>" << e.columna << "</td>";
        file << "<td>" << escaparHTML(e.gravedad) << "</td>";
        file << "</tr>";
    }

    file << "</table></body></html>";
}

// REPORTE 1: PACIENTES

void ReportGenerator::generarReportePacientes(const HospitalData& hospital, const string& ruta) {
    ofstream file(ruta);
    if (!file.is_open()) return;

    file << estiloBaseHTML("Reporte 1 - Historial de Pacientes");
    file << "<h2>Hospital: " << escaparHTML(hospital.getNombreHospital()) << "</h2>";
    file << "<table>";
    file << "<tr><th>#</th><th>Paciente</th><th>Edad</th><th>Tipo de Sangre</th><th>Habitación</th><th>Diagnóstico activo</th><th>Medicamento / Dosis</th><th>Estado</th></tr>";

    const auto& pacientes = hospital.getPacientes();
    const auto& diagnosticos = hospital.getDiagnosticos();

    for (size_t i = 0; i < pacientes.size(); i++) {
        const auto& p = pacientes[i];

        vector<Diagnostico> diagnosticosPaciente;
        for (const auto& d : diagnosticos) {
            if (d.getPaciente() == p.getNombre()) {
                diagnosticosPaciente.push_back(d);
            }
        }

        string diagnosticoActivo = "Sin diagnóstico registrado";
        string medicamentoDosis = "—";
        string estado = "SIN DIAG.";

        if (!diagnosticosPaciente.empty()) {
            diagnosticoActivo = diagnosticosPaciente[0].getEnfermedad();
            medicamentoDosis = diagnosticosPaciente[0].getMedicamento() + " / " + diagnosticosPaciente[0].getDosis();
            estado = "ACTIVO";
        }

        if (diagnosticosPaciente.size() > 1) {
            estado = "CRITICO";
        }

        file << "<tr>";
        file << "<td>" << (i + 1) << "</td>";
        file << "<td>" << escaparHTML(p.getNombre()) << "</td>";
        file << "<td>" << p.getEdad() << "</td>";
        file << "<td>" << escaparHTML(p.getTipoSangre()) << "</td>";
        file << "<td>" << p.getHabitacion() << "</td>";
        file << "<td>" << escaparHTML(diagnosticoActivo) << "</td>";
        file << "<td>" << escaparHTML(medicamentoDosis) << "</td>";
        file << "<td class='" << claseEstadoPaciente(estado) << "'>" << estado << "</td>";
        file << "</tr>";
    }

    file << "</table></body></html>";
}

// REPORTE 2: MEDICOS

void ReportGenerator::generarReporteMedicos(const HospitalData& hospital, const string& ruta) {
    ofstream file(ruta);
    if (!file.is_open()) return;

    auto generarBarra = [](double porcentaje) {
        int bloques = static_cast<int>(porcentaje / 5.0);
        string barra;
        for (int i = 0; i < bloques; i++) barra += "█";
        for (int i = bloques; i < 20; i++) barra += "░";
        return barra;
    };

    auto nivelCarga = [](int totalCitas) {
        if (totalCitas >= 1 && totalCitas <= 3) return string("BAJA");
        if (totalCitas >= 4 && totalCitas <= 6) return string("NORMAL");
        if (totalCitas >= 7 && totalCitas <= 8) return string("ALTA");
        return string("SATURADA");
    };

    file << estiloBaseHTML("Reporte 2 - Carga de Médicos por Especialidad");
    file << "<h2>Hospital: " << escaparHTML(hospital.getNombreHospital()) << "</h2>";
    file << "<table>";
    file << "<tr>"
         << "<th>#</th>"
         << "<th>Médico</th>"
         << "<th>Código</th>"
         << "<th>Especialidad</th>"
         << "<th>Citas Prog.</th>"
         << "<th>Pacientes Distintos</th>"
         << "<th>Nivel de Carga</th>"
         << "<th>Carga Relativa</th>"
         << "</tr>";

    const auto& medicos = hospital.getMedicos();
    const auto& citas = hospital.getCitas();

    int maxCitas = 0;
    for (const auto& m : medicos) {
        int totalCitas = 0;
        for (const auto& c : citas) {
            if (c.getMedico() == m.getNombre() || c.getMedico() == m.getCodigo()) {
                totalCitas++;
            }
        }
        maxCitas = max(maxCitas, totalCitas);
    }

    for (size_t i = 0; i < medicos.size(); i++) {
        const auto& m = medicos[i];
        int totalCitas = 0;
        set<string> pacientesUnicos;

        for (const auto& c : citas) {
            if (c.getMedico() == m.getNombre() || c.getMedico() == m.getCodigo()) {
                totalCitas++;
                pacientesUnicos.insert(c.getPaciente());
            }
        }

        double porcentaje = (maxCitas > 0) ? (static_cast<double>(totalCitas) * 100.0 / maxCitas) : 0.0;
        string nivel = nivelCarga(totalCitas);

        file << "<tr>";
        file << "<td>" << (i + 1) << "</td>";
        file << "<td>" << escaparHTML(m.getNombre()) << "</td>";
        file << "<td>" << escaparHTML(m.getCodigo()) << "</td>";
        file << "<td>" << escaparHTML(m.getEspecialidad()) << "</td>";
        file << "<td>" << totalCitas << "</td>";
        file << "<td>" << pacientesUnicos.size() << "</td>";
        file << "<td class='" << claseNivelCarga(nivel) << "'>" << nivel << "</td>";
        file << "<td>" << generarBarra(porcentaje) << " " << static_cast<int>(porcentaje) << "%</td>";
        file << "</tr>";
    }

    file << "</table></body></html>";
}

// REPORTE 3: AGENDA

void ReportGenerator::generarReporteAgenda(const HospitalData& hospital, const string& ruta) {
    ofstream file(ruta);
    if (!file.is_open()) return;

    file << estiloBaseHTML("Reporte 3 - Agenda de Citas");
    file << "<h2>Hospital: " << escaparHTML(hospital.getNombreHospital()) << "</h2>";
    file << "<table>";
    file << "<tr><th>#</th><th>Fecha</th><th>Hora</th><th>Paciente</th><th>Médico</th><th>Especialidad</th><th>Estado</th></tr>";

    vector<Cita> citas = hospital.getCitas();
    const auto& medicos = hospital.getMedicos();

    sort(citas.begin(), citas.end(), [](const Cita& a, const Cita& b) {
        if (a.getFecha() != b.getFecha()) return a.getFecha() < b.getFecha();
        if (a.getHora() != b.getHora()) return a.getHora() < b.getHora();
        if (a.getMedico() != b.getMedico()) return a.getMedico() < b.getMedico();
        return a.getPaciente() < b.getPaciente();
    });

    map<string, int> contadorGrupo;
    for (const auto& c : citas) {
        string clave = c.getMedico() + "|" + c.getFecha() + "|" + c.getHora();
        contadorGrupo[clave]++;
    }

    map<string, int> aparicionActual;

    for (size_t i = 0; i < citas.size(); i++) {
        const auto& c = citas[i];
        string clave = c.getMedico() + "|" + c.getFecha() + "|" + c.getHora();
        aparicionActual[clave]++;

        string especialidad = "No definida";
        for (const auto& m : medicos) {
            if (c.getMedico() == m.getNombre() || c.getMedico() == m.getCodigo()) {
                especialidad = m.getEspecialidad();
                break;
            }
        }

        string estado;
        bool conflicto = false;

        if (contadorGrupo[clave] > 1 && aparicionActual[clave] > 1) {
            estado = "CONFLICTO";
            conflicto = true;
        } else {
            estado = "CONFIRMADA";
        }

        if (!conflicto) {
            // comparación simple por formato AAAA-MM-DD
            if (!c.getFecha().empty() && c.getFecha() > "2025-04-10") {
                estado = "PENDIENTE";
            }
        }

        file << "<tr" << (conflicto ? " class='fila-conflicto'" : "") << ">";
        file << "<td>" << (i + 1) << "</td>";
        file << "<td>" << escaparHTML(c.getFecha()) << "</td>";
        file << "<td>" << escaparHTML(c.getHora()) << "</td>";
        file << "<td>" << escaparHTML(c.getPaciente()) << "</td>";
        file << "<td>" << escaparHTML(c.getMedico()) << "</td>";
        file << "<td>" << escaparHTML(especialidad) << "</td>";
        file << "<td class='estado-celda " << claseEstadoAgenda(estado) << "'>" << estado << "</td>";
        file << "</tr>";
    }

    file << "</table></body></html>";
}
// REPORTE 4: ESTADISTICO

void ReportGenerator::generarReporteEstadistico(const HospitalData& hospital, const string& ruta) {
    ofstream file(ruta);
    if (!file.is_open()) return;

    auto generarBarra = [](double porcentaje) {
        int bloques = static_cast<int>(porcentaje / 5.0); // 20 bloques
        string barra;
        for (int i = 0; i < bloques; i++) barra += "█";
        for (int i = bloques; i < 20; i++) barra += "░";
        return barra;
    };

    const auto& pacientes = hospital.getPacientes();
    const auto& medicos = hospital.getMedicos();
    const auto& citas = hospital.getCitas();
    const auto& diagnosticos = hospital.getDiagnosticos();


    // 1. Métricas generales


    string nombreHospital = hospital.getNombreHospital().empty()
                                ? "No definido"
                                : hospital.getNombreHospital();

    // Conflictos de horario
    int conflictos = 0;
    for (size_t i = 0; i < citas.size(); i++) {
        for (size_t j = i + 1; j < citas.size(); j++) {
            if (citas[i].getFecha() == citas[j].getFecha() &&
                citas[i].getHora() == citas[j].getHora() &&
                citas[i].getMedico() == citas[j].getMedico()) {
                conflictos++;
            }
        }
    }

    // Pacientes con diagnóstico activo
    set<string> pacientesConDiagnostico;
    for (const auto& d : diagnosticos) {
        pacientesConDiagnostico.insert(d.getPaciente());
    }

    double porcentajeActivos = 0.0;
    if (!pacientes.empty()) {
        porcentajeActivos = (static_cast<double>(pacientesConDiagnostico.size()) * 100.0) / pacientes.size();
    }

    // Medicamento más frecuente
    map<string, set<string>> pacientesPorMedicamento;
    for (const auto& d : diagnosticos) {
        pacientesPorMedicamento[d.getMedicamento()].insert(d.getPaciente());
    }

    string medicamentoFrecuente = "No definido";
    int totalPacientesMedicamento = 0;

    for (const auto& par : pacientesPorMedicamento) {
        if (static_cast<int>(par.second.size()) > totalPacientesMedicamento) {
            medicamentoFrecuente = par.first;
            totalPacientesMedicamento = static_cast<int>(par.second.size());
        }
    }

    // Especialidad con mayor carga y médico correspondiente
    map<string, int> citasPorEspecialidad;
    map<string, string> especialidadPorMedicoNombre;
    map<string, string> especialidadPorMedicoCodigo;
    map<string, int> citasPorMedico;

    for (const auto& m : medicos) {
        especialidadPorMedicoNombre[m.getNombre()] = m.getEspecialidad();
        especialidadPorMedicoCodigo[m.getCodigo()] = m.getEspecialidad();
        citasPorMedico[m.getNombre()] = 0;
        citasPorMedico[m.getCodigo()] = 0;
    }

    for (const auto& c : citas) {
        if (especialidadPorMedicoNombre.count(c.getMedico())) {
            string esp = especialidadPorMedicoNombre[c.getMedico()];
            citasPorEspecialidad[esp]++;
            citasPorMedico[c.getMedico()]++;
        } else if (especialidadPorMedicoCodigo.count(c.getMedico())) {
            string esp = especialidadPorMedicoCodigo[c.getMedico()];
            citasPorEspecialidad[esp]++;
            citasPorMedico[c.getMedico()]++;
        }
    }

    string especialidadMayorCarga = "No definido";
    int maxCitasEspecialidad = 0;
    for (const auto& par : citasPorEspecialidad) {
        if (par.second > maxCitasEspecialidad) {
            especialidadMayorCarga = par.first;
            maxCitasEspecialidad = par.second;
        }
    }

    string medicoMayorCarga = "No definido";
    int maxCitasMedico = -1;
    for (const auto& m : medicos) {
        if (m.getEspecialidad() == especialidadMayorCarga) {
            int total = 0;
            for (const auto& c : citas) {
                if (c.getMedico() == m.getNombre() || c.getMedico() == m.getCodigo()) {
                    total++;
                }
            }
            if (total > maxCitasMedico) {
                maxCitasMedico = total;
                medicoMayorCarga = m.getNombre();
            }
        }
    }

    // Promedio de edad
    double promedioEdad = 0.0;
    if (!pacientes.empty()) {
        int sumaEdades = 0;
        for (const auto& p : pacientes) {
            sumaEdades += p.getEdad();
        }
        promedioEdad = static_cast<double>(sumaEdades) / pacientes.size();
    }


    // 2. Distribución por especialidad

    map<string, int> medicosPorEspecialidad;
    map<string, int> citasTotalesPorEspecialidad;
    map<string, set<string>> pacientesDistintosPorEspecialidad;

    for (const auto& m : medicos) {
        medicosPorEspecialidad[m.getEspecialidad()]++;
    }

    for (const auto& c : citas) {
        string especialidad = "";

        for (const auto& m : medicos) {
            if (c.getMedico() == m.getNombre() || c.getMedico() == m.getCodigo()) {
                especialidad = m.getEspecialidad();
                break;
            }
        }

        if (!especialidad.empty()) {
            citasTotalesPorEspecialidad[especialidad]++;
            pacientesDistintosPorEspecialidad[especialidad].insert(c.getPaciente());
        }
    }

    // =========================
    // HTML
    // =========================

    file << estiloBaseHTML("Reporte 4 - Estadístico General");
    file << "<h2>Hospital: " << escaparHTML(nombreHospital) << "</h2>";

    // Sección 1
    file << "<h2>Resumen General</h2>";
    file << "<div class='grid'>";
    file << "<div class='metric'><h3>Total de Pacientes</h3><p>" << pacientes.size() << "</p></div>";
    file << "<div class='metric'><h3>Total de Médicos</h3><p>" << medicos.size() << "</p></div>";
    file << "<div class='metric'><h3>Total de Citas</h3><p>" << citas.size() << "</p></div>";
    file << "<div class='metric'><h3>Citas con Conflicto</h3><p>" << conflictos << "</p></div>";
    file << "</div>";

    file << "<table>";
    file << "<tr><th>Métrica</th><th>Valor</th></tr>";
    file << "<tr><td>Porcentaje de pacientes con diagnóstico activo</td><td>"
         << porcentajeActivos << "%</td></tr>";
    file << "<tr><td>Medicamento más frecuentemente prescrito</td><td>"
         << escaparHTML(medicamentoFrecuente) << " (" << totalPacientesMedicamento << " pacientes)</td></tr>";
    file << "<tr><td>Especialidad con mayor carga de citas</td><td>"
         << escaparHTML(especialidadMayorCarga) << "</td></tr>";
    file << "<tr><td>Médico con mayor carga dentro de esa especialidad</td><td>"
         << escaparHTML(medicoMayorCarga) << "</td></tr>";
    file << "<tr><td>Promedio de edad de los pacientes</td><td>"
         << promedioEdad << "</td></tr>";
    file << "</table>";

    // Sección 2
    file << "<h2>Distribución de carga por especialidad</h2>";
    file << "<table>";
    file << "<tr>"
         << "<th>Especialidad</th>"
         << "<th>Número de Médicos</th>"
         << "<th>Citas Totales</th>"
         << "<th>Pacientes Distintos</th>"
         << "<th>% sobre el total</th>"
         << "<th>Barra de Carga</th>"
         << "</tr>";

    int totalCitasHospital = static_cast<int>(citas.size());

    for (const auto& par : medicosPorEspecialidad) {
        const string& especialidad = par.first;
        int numeroMedicos = par.second;
        int citasEspecialidad = citasTotalesPorEspecialidad[especialidad];
        int pacientesDistintos = static_cast<int>(pacientesDistintosPorEspecialidad[especialidad].size());

        double porcentaje = 0.0;
        if (totalCitasHospital > 0) {
            porcentaje = (static_cast<double>(citasEspecialidad) * 100.0) / totalCitasHospital;
        }

        string claseFila = (porcentaje > 80.0) ? "critico" : "";
        string claseBarra = claseBarraPorcentaje(porcentaje);

        file << "<tr class='" << claseFila << "'>";
        file << "<td>" << escaparHTML(especialidad) << "</td>";
        file << "<td>" << numeroMedicos << "</td>";
        file << "<td>" << citasEspecialidad << "</td>";
        file << "<td>" << pacientesDistintos << "</td>";
        file << "<td>" << porcentaje << "%</td>";
        file << "<td><span class='" << claseBarra << "'>"
             << generarBarra(porcentaje) << " " << static_cast<int>(porcentaje) << "%</span></td>";
        file << "</tr>";
        file << "</tr>";
    }

    if (medicosPorEspecialidad.empty()) {
        file << "<tr><td colspan='6'>No hay especialidades registradas.</td></tr>";
    }

    file << "</table>";
    file << "</body></html>";
}
// GRAPHVIZ DOT

void ReportGenerator::generarDotHospital(const HospitalData& hospital, const string& ruta) {
    ofstream file(ruta);
    if (!file.is_open()) return;

    file << "digraph Hospital {\n";
    file << "    rankdir=LR;\n";
    file << "    node [shape=box, style=filled, fillcolor=lightblue, fontname=\"Arial\"];\n\n";

    file << "    hospital [label=\"HOSPITAL\\n" << hospital.getNombreHospital() << "\", fillcolor=lightgoldenrod1];\n";
    file << "    pacientes [label=\"PACIENTES\", fillcolor=lightgreen];\n";
    file << "    medicos [label=\"MEDICOS\", fillcolor=lightpink];\n";
    file << "    citas [label=\"CITAS\", fillcolor=lightcyan];\n";
    file << "    diagnosticos [label=\"DIAGNOSTICOS\", fillcolor=thistle];\n\n";

    file << "    hospital -> pacientes;\n";
    file << "    hospital -> medicos;\n";
    file << "    hospital -> citas;\n";
    file << "    hospital -> diagnosticos;\n\n";

    // Pacientes
    for (size_t i = 0; i < hospital.getPacientes().size(); i++) {
        const auto& p = hospital.getPacientes()[i];
        string id = "paciente_" + to_string(i);
        file << "    " << id << " [label=\"" << p.getNombre() << "\\nEdad: " << p.getEdad()
             << "\\nSangre: " << p.getTipoSangre() << "\", fillcolor=lightgreen];\n";
        file << "    pacientes -> " << id << ";\n";
    }
    file << "\n";

    // Medicos
    for (size_t i = 0; i < hospital.getMedicos().size(); i++) {
        const auto& m = hospital.getMedicos()[i];
        string id = "medico_" + to_string(i);
        file << "    " << id << " [label=\"" << m.getNombre() << "\\n" << m.getEspecialidad()
             << "\\n" << m.getCodigo() << "\", fillcolor=lightpink];\n";
        file << "    medicos -> " << id << ";\n";
    }
    file << "\n";

    // Citas
    for (size_t i = 0; i < hospital.getCitas().size(); i++) {
        const auto& c = hospital.getCitas()[i];
        string id = "cita_" + to_string(i);
        file << "    " << id << " [label=\""
             << c.getFecha() << " " << c.getHora()
             << "\\nPaciente: " << c.getPaciente()
             << "\\nMedico: " << c.getMedico()
             << "\", fillcolor=lightcyan];\n";
        file << "    citas -> " << id << ";\n";
    }
    file << "\n";

    // Diagnosticos
    for (size_t i = 0; i < hospital.getDiagnosticos().size(); i++) {
        const auto& d = hospital.getDiagnosticos()[i];
        string id = "diag_" + to_string(i);
        file << "    " << id << " [label=\"Paciente: " << d.getPaciente()
             << "\\nCondicion: " << d.getEnfermedad()
             << "\\nMedicamento: " << d.getMedicamento()
             << "\\nDosis: " << d.getDosis()
             << "\", fillcolor=thistle];\n";
        file << "    diagnosticos -> " << id << ";\n";
    }
    file << "\n";

    file << "}\n";
}