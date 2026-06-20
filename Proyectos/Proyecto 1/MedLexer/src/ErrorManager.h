#ifndef ERRORMANAGER_H
#define ERRORMANAGER_H

#include <string>
#include <vector>

struct LexicalError {
    int numero;
    std::string lexema;
    std::string tipo;
    std::string descripcion;
    int linea;
    int columna;
    std::string gravedad;
};

class ErrorManager {
private:
    std::vector<LexicalError> errores;
    int contador;

public:
    ErrorManager();

    void agregarError(
        const std::string& lexema,
        const std::string& tipo,
        const std::string& descripcion,
        int linea,
        int columna,
        const std::string& gravedad
    );

    const std::vector<LexicalError>& obtenerErrores() const;
    bool hayErrores() const;
    void limpiar();
};

#endif