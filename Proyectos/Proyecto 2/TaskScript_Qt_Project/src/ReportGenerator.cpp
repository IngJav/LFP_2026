#include "ReportGenerator.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <map>
#include <sstream>
#include <vector>

// CONSTRUCTOR
ReportGenerator::ReportGenerator(const std::string& outputDirectory)
    : outputDirectory(outputDirectory) {
}

std::string ReportGenerator::getOutputDirectory() const {
    return outputDirectory;
}

// UTILIDADES HTML
std::string ReportGenerator::htmlEscape(const std::string& text) const {
    std::string result;

    for (char c : text) {
        switch (c) {
        case '&': result += "&amp;"; break;
        case '<': result += "&lt;"; break;
        case '>': result += "&gt;"; break;
        case '"': result += "&quot;"; break;
        case '\'': result += "&#39;"; break;
        default: result += c; break;
        }
    }

    return result;
}

//METODO DE LA MODIFICACIÓN
std::string ReportGenerator::csvEscape(const std::string& text) const{
    bool needsQuotes = text.find_first_of(",\"\n\r") != std::string::npos;
    if(!needsQuotes){
        return text;
    }
    std::string result = "\" ";
    for (char c : text){
        if(c == '"'){
            result += "\"\"";
        }else{
            result += c;
        }
    }
    result += "\" ";
    return result;
}

std::string ReportGenerator::priorityClass(const std::string& priority) const {
    if (priority == "ALTA") return "alta";
    if (priority == "MEDIA") return "media";
    if (priority == "BAJA") return "baja";
    return "sin-prioridad";
}

std::string ReportGenerator::errorTypeClass(const std::string& type) const {
    if (type == "Léxico") return "tipo-lexico";
    if (type == "Sintáctico") return "tipo-sintactico";
    return "";
}

std::string ReportGenerator::severityClass(const AnalysisError& error) const {
    if (error.severity == "CRITICO") return "gravedad-critico";
    if (error.type == "Léxico") return "gravedad-lexico";
    if (error.type == "Sintáctico") return "gravedad-sintactico";
    return "";
}

void ReportGenerator::writeFile(const std::string& filename, const std::string& content) const {
    std::filesystem::create_directories(outputDirectory);

    std::ofstream file(outputDirectory + "/" + filename, std::ios::out | std::ios::trunc);

    if (file.is_open()) {
        file << content;
    }
}

// CSS COMPARTIDO
std::string ReportGenerator::baseCss() const {
    return R"CSS(
        body {
            margin: 0;
            padding: 30px;
            font-family: Arial, Helvetica, sans-serif;
            background: #f4f7fb;
            color: #1f2937;
        }

        h1, h2, h3 {
            margin-top: 0;
        }

        .container {
            max-width: 1400px;
            margin: 0 auto;
            background: white;
            padding: 24px;
            border-radius: 14px;
            box-shadow: 0 10px 25px rgba(0,0,0,.08);
        }

        .subtitle {
            color: #4b5563;
            margin-top: -6px;
            margin-bottom: 18px;
        }

        .kanban {
            display: flex;
            gap: 18px;
            align-items: flex-start;
            overflow-x: auto;
            padding-bottom: 12px;
        }

        .column {
            min-width: 280px;
            max-width: 320px;
            background: #e5e7eb;
            border-radius: 12px;
            padding: 14px;
            flex: 0 0 auto;
        }

        .column h2 {
            font-size: 18px;
            margin-bottom: 12px;
        }

        .card {
            background: white;
            margin: 12px 0;
            padding: 14px;
            border-radius: 10px;
            box-shadow: 0 4px 12px rgba(0,0,0,.10);
        }

        .card h3 {
            font-size: 16px;
            margin-bottom: 8px;
        }

        .badge {
            display: inline-block;
            padding: 4px 8px;
            border-radius: 8px;
            font-size: 12px;
            font-weight: bold;
        }

        .alta {
            background: #dc2626;
            color: white;
        }

        .media {
            background: #facc15;
            color: #1f2937;
        }

        .baja {
            background: #16a34a;
            color: white;
        }

        .sin-prioridad {
            background: #6b7280;
            color: white;
        }

        .meta {
            font-size: 13px;
            color: #4b5563;
            margin-top: 6px;
        }

        .empty {
            background: #f9fafb;
            border: 1px dashed #9ca3af;
            padding: 12px;
            border-radius: 10px;
            color: #6b7280;
            font-size: 13px;
        }

        table {
            width: 100%;
            border-collapse: collapse;
            margin-top: 18px;
            font-size: 14px;
        }

        th {
            background: #0b84bf;
            color: white;
            text-align: left;
            padding: 10px;
        }

        td {
            padding: 10px;
            border-bottom: 1px solid #e5e7eb;
            vertical-align: top;
        }

        tr:nth-child(even) td {
            background: #f9fafb;
        }

        .bar {
            background: #e5e7eb;
            border-radius: 999px;
            overflow: hidden;
            height: 24px;
        }

        .bar span {
            display: block;
            height: 24px;
            background: #0b84bf;
            color: white;
            font-size: 12px;
            line-height: 24px;
            text-align: center;
            min-width: 34px;
        }

        .stats {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(180px, 1fr));
            gap: 14px;
            margin-top: 20px;
        }

        .stat {
            background: #eef6ff;
            border-left: 5px solid #0b84bf;
            border-radius: 10px;
            padding: 16px;
        }

        .stat strong {
            display: block;
            font-size: 28px;
            margin-top: 6px;
        }

        .tipo-lexico {
            color: #dc2626;
            font-weight: bold;
        }

        .tipo-sintactico {
            color: #f97316;
            font-weight: bold;
        }

        .gravedad-lexico {
            color: #dc2626;
            font-weight: bold;
        }

        .gravedad-sintactico {
            color: #f97316;
            font-weight: bold;
        }

        .gravedad-critico {
            background: #fee2e2;
            color: #b91c1c;
            font-weight: bold;
            padding: 4px 8px;
            border-radius: 8px;
        }
    )CSS";
}

// GENERACIÓN COMPLETA DE REPORTES
void ReportGenerator::generateAll(const Board& board,
                                  const std::vector<Token>& tokens,
                                  const std::vector<AnalysisError>& errors,
                                  const std::string& dotCode) const {
    std::filesystem::create_directories(outputDirectory);

    // REPORTE 1: TABLERO KANBAN VISUAL
    // IMPORTANTE:
    // Aquí se recorren TODAS las columnas encontradas en board.columns.
    // No hay filtro por nombre de columna.
    {
        std::ostringstream html;

        html << "<!DOCTYPE html><html><head><meta charset='UTF-8'>";
        html << "<title>Tablero Kanban</title>";
        html << "<style>" << baseCss() << "</style>";
        html << "</head><body>";

        html << "<div class='container'>";
        html << "<h1>" << htmlEscape(board.name) << "</h1>";
        html << "<p class='subtitle'>Reporte visual del tablero Kanban generado a partir del archivo .task.</p>";

        html << "<div class='stats'>";
        html << "<div class='stat'>Columnas detectadas<strong>" << board.columns.size() << "</strong></div>";
        html << "<div class='stat'>Total de tareas<strong>" << board.totalTasks() << "</strong></div>";
        html << "</div>";

        html << "<br>";
        html << "<div class='kanban'>";

        if (board.columns.empty()) {
            html << "<p class='empty'>No se detectaron columnas en el tablero.</p>";
        } else {
            for (const auto& column : board.columns) {
                html << "<div class='column'>";
                html << "<h2>" << htmlEscape(column.name) << " (" << column.tasks.size() << ")</h2>";

                if (column.tasks.empty()) {
                    html << "<p class='empty'>Sin tareas registradas.</p>";
                } else {
                    for (const auto& task : column.tasks) {
                        html << "<div class='card'>";
                        html << "<h3>" << htmlEscape(task.name) << "</h3>";

                        html << "<span class='badge " << priorityClass(task.priority) << "'>";
                        html << htmlEscape(task.priority);
                        html << "</span>";

                        if (!task.responsible.empty()) {
                            html << "<div class='meta'>Responsable: " << htmlEscape(task.responsible) << "</div>";
                        }
                        if (!task.dueDate.empty()) {
                            html << "<div class='meta'>Fecha límite: " << htmlEscape(task.dueDate) << "</div>";
                        }

                        html << "</div>";
                    }
                }

                html << "</div>";
            }
        }

        html << "</div>";
        html << "</div>";
        html << "</body></html>";

        writeFile("01_tablero_kanban.html", html.str());
    }

    // REPORTE 2: CARGA POR RESPONSABLE
    // IMPORTANTE:
    // Cuenta tareas de TODAS las columnas.
    {
        struct Workload {
            int total = 0;
            int alta = 0;
            int media = 0;
            int baja = 0;
        };

        std::map<std::string, Workload> workload;

        for (const auto& column : board.columns) {
            for (const auto& task : column.tasks) {
                std::string responsible = task.responsible.empty()
                ? "Sin responsable"
                : task.responsible;

                auto& item = workload[responsible];
                item.total++;

                if (task.priority == "ALTA") {
                    item.alta++;
                } else if (task.priority == "MEDIA") {
                    item.media++;
                } else if (task.priority == "BAJA") {
                    item.baja++;
                }
            }
        }

        int totalTasks = std::max(1, board.totalTasks());

        std::ostringstream html;

        html << "<!DOCTYPE html><html><head><meta charset='UTF-8'>";
        html << "<title>Carga por Responsable</title>";
        html << "<style>" << baseCss() << "</style>";
        html << "</head><body>";

        html << "<div class='container'>";
        html << "<h1>Carga por Responsable</h1>";
        html << "<p class='subtitle'>Este reporte calcula la carga de trabajo considerando todas las columnas del tablero.</p>";

        html << "<div class='stats'>";
        html << "<div class='stat'>Responsables<strong>" << workload.size() << "</strong></div>";
        html << "<div class='stat'>Total de tareas<strong>" << board.totalTasks() << "</strong></div>";
        html << "</div>";

        html << "<table><thead><tr>";
        html << "<th>Responsable</th>";
        html << "<th>Tareas Asignadas</th>";
        html << "<th>Alta</th>";
        html << "<th>Media</th>";
        html << "<th>Baja</th>";
        html << "<th>Distribución</th>";
        html << "</tr></thead><tbody>";

        if (workload.empty()) {
            html << "<tr>";
            html << "<td colspan='6'>No hay tareas asignadas.</td>";
            html << "</tr>";
        } else {
            for (const auto& pair : workload) {
                int percent = static_cast<int>((pair.second.total * 100.0) / totalTasks + 0.5);

                html << "<tr>";
                html << "<td>" << htmlEscape(pair.first) << "</td>";
                html << "<td>" << pair.second.total << "</td>";
                html << "<td>" << pair.second.alta << "</td>";
                html << "<td>" << pair.second.media << "</td>";
                html << "<td>" << pair.second.baja << "</td>";
                html << "<td><div class='bar'><span style='width:" << percent << "%'>";
                html << percent << "%";
                html << "</span></div></td>";
                html << "</tr>";
            }
        }

        html << "</tbody></table>";
        html << "</div>";
        html << "</body></html>";

        writeFile("02_carga_responsable.html", html.str());
    }

    // REPORTE 3: RESUMEN DEL TABLERO
    // IMPORTANTE:
    // Resume TODAS las columnas dinámicas.
    {
        int alta = 0;
        int media = 0;
        int baja = 0;
        int sinPrioridad = 0;

        for (const auto& column : board.columns) {
            for (const auto& task : column.tasks) {
                if (task.priority == "ALTA") {
                    alta++;
                } else if (task.priority == "MEDIA") {
                    media++;
                } else if (task.priority == "BAJA") {
                    baja++;
                } else {
                    sinPrioridad++;
                }
            }
        }

        std::ostringstream html;

        html << "<!DOCTYPE html><html><head><meta charset='UTF-8'>";
        html << "<title>Resumen del Tablero</title>";
        html << "<style>" << baseCss() << "</style>";
        html << "</head><body>";

        html << "<div class='container'>";
        html << "<h1>Resumen del Tablero</h1>";
        html << "<p class='subtitle'>Resumen general tomando en cuenta todas las columnas declaradas en el archivo.</p>";

        html << "<div class='stats'>";
        html << "<div class='stat'>Columnas<strong>" << board.columns.size() << "</strong></div>";
        html << "<div class='stat'>Tareas<strong>" << board.totalTasks() << "</strong></div>";
        html << "<div class='stat'>Alta<strong>" << alta << "</strong></div>";
        html << "<div class='stat'>Media<strong>" << media << "</strong></div>";
        html << "<div class='stat'>Baja<strong>" << baja << "</strong></div>";
        html << "<div class='stat'>Sin prioridad<strong>" << sinPrioridad << "</strong></div>";
        html << "</div>";

        html << "<table><thead><tr>";
        html << "<th>Columna</th>";
        html << "<th>Total</th>";
        html << "<th>Alta</th>";
        html << "<th>Media</th>";
        html << "<th>Baja</th>";
        html << "<th>Sin prioridad</th>";
        html << "</tr></thead><tbody>";

        if (board.columns.empty()) {
            html << "<tr>";
            html << "<td colspan='6'>No se detectaron columnas.</td>";
            html << "</tr>";
        } else {
            for (const auto& column : board.columns) {
                int cAlta = 0;
                int cMedia = 0;
                int cBaja = 0;
                int cSinPrioridad = 0;

                for (const auto& task : column.tasks) {
                    if (task.priority == "ALTA") {
                        cAlta++;
                    } else if (task.priority == "MEDIA") {
                        cMedia++;
                    } else if (task.priority == "BAJA") {
                        cBaja++;
                    } else {
                        cSinPrioridad++;
                    }
                }

                html << "<tr>";
                html << "<td>" << htmlEscape(column.name) << "</td>";
                html << "<td>" << column.tasks.size() << "</td>";
                html << "<td>" << cAlta << "</td>";
                html << "<td>" << cMedia << "</td>";
                html << "<td>" << cBaja << "</td>";
                html << "<td>" << cSinPrioridad << "</td>";
                html << "</tr>";
            }
        }

        html << "</tbody></table>";
        html << "</div>";
        html << "</body></html>";

        writeFile("03_resumen_tablero.html", html.str());
    }

    // REPORTE 4: TOKENS Y ERRORES
    generateDiagnostics(tokens, errors);

    // ÁRBOL DE DERIVACIÓN
    writeFile("arbol.dot", dotCode);
}

// REPORTE DIAGNÓSTICO: TOKENS Y ERRORES
void ReportGenerator::generateDiagnostics(const std::vector<Token>& tokens,
                                          const std::vector<AnalysisError>& errors) const {
    std::filesystem::create_directories(outputDirectory);

    std::ostringstream html;

    html << "<!DOCTYPE html><html><head><meta charset='UTF-8'>";
    html << "<title>Tokens y Errores</title>";
    html << "<style>" << baseCss() << "</style>";
    html << "</head><body>";

    html << "<div class='container'>";

    // TABLA DE TOKENS
    html << "<h1>Tabla de Tokens</h1>";
    html << "<p class='subtitle'>Listado completo de tokens reconocidos por el analizador léxico.</p>";

    html << "<table><thead><tr>";
    html << "<th>No.</th>";
    html << "<th>Lexema</th>";
    html << "<th>Tipo</th>";
    html << "<th>Línea</th>";
    html << "<th>Columna</th>";
    html << "</tr></thead><tbody>";

    if (tokens.empty()) {
        html << "<tr>";
        html << "<td colspan='5'>No se generaron tokens.</td>";
        html << "</tr>";
    } else {
        for (const auto& token : tokens) {
            html << "<tr>";
            html << "<td>" << token.number << "</td>";
            html << "<td>" << htmlEscape(token.lexeme) << "</td>";
            html << "<td>" << htmlEscape(tokenTypeToString(token.type)) << "</td>";
            html << "<td>" << token.line << "</td>";
            html << "<td>" << token.column << "</td>";
            html << "</tr>";
        }
    }

    html << "</tbody></table>";

    // TABLA DE ERRORES
    html << "<h1>Tabla de Errores</h1>";
    html << "<p class='subtitle'>Errores léxicos y sintácticos detectados durante el análisis.</p>";

    html << "<table><thead><tr>";
    html << "<th>No.</th>";
    html << "<th>Lexema</th>";
    html << "<th>Tipo</th>";
    html << "<th>Descripción</th>";
    html << "<th>Línea</th>";
    html << "<th>Columna</th>";
    html << "<th>Gravedad</th>";
    html << "</tr></thead><tbody>";

    if (errors.empty()) {
        html << "<tr>";
        html << "<td colspan='7'>No se encontraron errores.</td>";
        html << "</tr>";
    } else {
        for (const auto& error : errors) {
            html << "<tr>";
            html << "<td>" << error.number << "</td>";
            html << "<td>" << htmlEscape(error.lexeme) << "</td>";

            html << "<td class='" << errorTypeClass(error.type) << "'>";
            html << htmlEscape(error.type);
            html << "</td>";

            html << "<td>" << htmlEscape(error.description) << "</td>";
            html << "<td>" << error.line << "</td>";
            html << "<td>" << error.column << "</td>";

            html << "<td><span class='" << severityClass(error) << "'>";
            html << htmlEscape(error.severity);
            html << "</span></td>";

            html << "</tr>";
        }
    }

    html << "</tbody></table>";

    html << "</div>";
    html << "</body></html>";

    writeFile("04_tokens_errores.html", html.str());
}

//METODO PARA EL CSV
void ReportGenerator::generateCSV(const std::vector<Token>& tokens) const{
    std::filesystem::create_directories(outputDirectory);
    std::string filePath = outputDirectory + "\tokens.csv";
    std::ofstream file(filePath, std::ios::out | std::ios::trunc);
    if(!file.is_open()){
        return;
    }

    file << "\xEF\xBB\xBF";
    file << "número, lexema, tipo de token, línea, columna \n";
    for (const auto& token :tokens){
        file <<token.number << ","
             <<csvEscape(token.lexeme) << ","
             <<csvEscape(tokenTypeToString(token.type)) << ","
             <<token.line <<","
             <<token.column<< "\n";
    }
    file.close();
}