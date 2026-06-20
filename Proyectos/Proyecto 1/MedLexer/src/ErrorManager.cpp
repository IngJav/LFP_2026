#include "ErrorManager.h"

ErrorManager::ErrorManager() : contador(1) {
}

void ErrorManager::agregarError(
    const std::string& lexema,
    const std::string& tipo,
    const std::string& descripcion,
    int linea,
    int columna,
    const std::string& gravedad
) {
    LexicalError error;
    error.numero = contador++;
    error.lexema = lexema;
    error.tipo = tipo;
    error.descripcion = descripcion;
    error.linea = linea;
    error.columna = columna;
    error.gravedad = gravedad;

    errores.push_back(error);
}

const std::vector<LexicalError>& ErrorManager::obtenerErrores() const {
    return errores;
}

bool ErrorManager::hayErrores() const {
    return !errores.empty();
}

void ErrorManager::limpiar() {
    errores.clear();
    contador = 1;
}