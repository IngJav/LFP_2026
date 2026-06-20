#include "ErrorManager.h"

ErrorManager::ErrorManager() : counter(1) {}

void ErrorManager::addLexicalError(const std::string& lexeme,
                                   const std::string& description,
                                   int line,
                                   int column,
                                   const std::string& severity) {
    errors.push_back({counter++, lexeme, "Léxico", description, line, column, severity});
}

void ErrorManager::addSyntaxError(const std::string& lexeme,
                                  const std::string& description,
                                  int line,
                                  int column,
                                  const std::string& severity) {
    errors.push_back({counter++, lexeme, "Sintáctico", description, line, column, severity});
}

bool ErrorManager::hasErrors() const {
    return !errors.empty();
}

const std::vector<AnalysisError>& ErrorManager::getErrors() const {
    return errors;
}

void ErrorManager::clear() {
    errors.clear();
    counter = 1;
}
