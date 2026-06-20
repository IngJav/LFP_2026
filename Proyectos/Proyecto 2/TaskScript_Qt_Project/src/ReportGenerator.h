#ifndef REPORT_GENERATOR_H
#define REPORT_GENERATOR_H

#include "TaskModel.h"
#include "Token.h"
#include "ErrorManager.h"

#include <string>
#include <vector>

class ReportGenerator {
private:
    std::string outputDirectory;

    // Escapa caracteres especiales para que no rompan el HTML.
    std::string htmlEscape(const std::string& text) const;

    // Devuelve la clase CSS según prioridad.
    std::string priorityClass(const std::string& priority) const;

    //Implementación de la exportación CSV
    std::string csvEscape(const std::string& text) const;

    // Clases CSS para pintar errores.
    std::string errorTypeClass(const std::string& type) const;
    std::string severityClass(const AnalysisError& error) const;

    // Escribe un archivo en la carpeta de reportes.
    void writeFile(const std::string& filename, const std::string& content) const;

    // CSS base compartido por todos los reportes.
    std::string baseCss() const;

public:
    explicit ReportGenerator(const std::string& outputDirectory);
    //Método implementado en la modificación
    void generateCSV(const std::vector<Token>& tokens) const;

    void generateAll(const Board& board,
                     const std::vector<Token>& tokens,
                     const std::vector<AnalysisError>& errors,
                     const std::string& dotCode) const;

    void generateDiagnostics(const std::vector<Token>& tokens,
                             const std::vector<AnalysisError>& errors) const;

    std::string getOutputDirectory() const;
};

#endif