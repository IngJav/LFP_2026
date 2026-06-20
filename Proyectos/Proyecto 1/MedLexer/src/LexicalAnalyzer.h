#ifndef LEXICALANALYZER_H
#define LEXICALANALYZER_H

#include <string>
#include <vector>
#include "Token.h"
#include "ErrorManager.h"

class LexicalAnalyzer {
private:
    enum class Estado {
        S0,   // inicial
        S1,   // dentro de cadena
        S2,   // 1er digito numerico
        S3,   // 2do digito numerico
        S4,   // 3er digito fecha
        S5,   // 4to digito fecha
        S6,   // primer guion de fecha
        S7,   // dos puntos de hora
        S8,   // primer digito mes
        S9,   // primer digito minutos
        S10,  // segundo digito mes
        S11,  // segundo guion fecha
        S12   // primer digito dia
    };

    enum class ClaseEntrada {
        LETRA,
        DIGITO,
        GUION,
        DOS_PUNTOS,
        SIMBOLO,
        COMILLA,
        BLANCO,
        OTRO,
        FIN
    };

    std::string input;
    size_t pos;
    int linea;
    int columna;
    ErrorManager* errorManager;
    std::vector<Token> tokens;

    bool analizadoCompleto;
    size_t indiceTokenActual;

    bool isAtEnd() const;
    char peek() const;
    char peekNext() const;
    char advance();

    bool esLetra(char c) const;
    bool esDigito(char c) const;
    bool esEspacio(char c) const;
    bool esSimbolo(char c) const;
    bool esCaracterIdentificador(char c) const;

    ClaseEntrada clasificarEntrada(char c) const;

    Token crearToken(const std::string& lexema, TokenType tipo, int linea, int columna);
    Token crearErrorToken(
        const std::string& lexema,
        const std::string& tipoError,
        const std::string& descripcion,
        int linea,
        int columna,
        const std::string& gravedad
    );

    TokenType identificarPalabra(const std::string& lexema) const;
    TokenType tipoSimbolo(char c) const;

    bool esFechaValida(const std::string& fecha) const;
    bool esHoraValida(const std::string& hora) const;
    bool esTipoSangreValido(const std::string& valor) const;
    bool esEspecialidadValida(const std::string& valor) const;
    bool esDosisValida(const std::string& valor) const;
    bool esIDValido(const std::string& valor) const;

    void analizarTodo();

public:
    LexicalAnalyzer(const std::string& input, ErrorManager* errorManager);

    Token nextToken();
    std::vector<Token> obtenerTokens() const;
};

#endif
