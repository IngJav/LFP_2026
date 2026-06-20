#ifndef ERROR_MANAGER_H
#define ERROR_MANAGER_H

#include <string>
#include <vector>

// Representa un error detectado durante el análisis léxico o sintáctico.
struct AnalysisError {
    int number;                 // Número correlativo del error
    std::string lexeme;         // Lexema o token que causó el error
    std::string type;           // Léxico o Sintáctico
    std::string description;    // Descripción clara del problema
    int line;                   // Línea donde ocurrió
    int column;                 // Columna donde ocurrió
    std::string severity;       // ERROR o CRITICO
};

// Administra y acumula todos los errores encontrados durante el análisis.
class ErrorManager {
private:
    std::vector<AnalysisError> errors;
    int counter;

public:
    ErrorManager();

    void addLexicalError(const std::string& lexeme,
                         const std::string& description,
                         int line,
                         int column,
                         const std::string& severity = "ERROR");

    void addSyntaxError(const std::string& lexeme,
                        const std::string& description,
                        int line,
                        int column,
                        const std::string& severity = "ERROR");

    bool hasErrors() const;
    const std::vector<AnalysisError>& getErrors() const;
    void clear();
};

#endif
