#ifndef LEXICAL_ANALYZER_H
#define LEXICAL_ANALYZER_H

#include <string>
#include <vector>

#include "Token.h"
#include "ErrorManager.h"

class LexicalAnalyzer {
private:
    // ESTADOS DEL AFD
    enum class Estado {
        S0,   // Estado inicial
        S1,   // Dentro de cadena
        S2,   // Primer dígito numérico
        S3,   // Segundo dígito numérico
        S4,   // Tercer dígito numérico
        S5,   // Cuarto dígito numérico o entero largo
        S6,   // Primer guion de fecha
        S7,   // Primer dígito del mes
        S8,   // Segundo dígito del mes
        S9,   // Segundo guion de fecha
        S10,  // Primer dígito del día
        S11,  // Segundo dígito del día
        S12   // Fecha completa
    };

    // CLASES DE ENTRADA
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

    // CONTROL DEL RECORRIDO
    std::string input;
    size_t pos;
    int linea;
    int columna;
    int contadorToken;

    ErrorManager& errorManager;
    std::vector<Token> tokens;

    bool analizadoCompleto;
    size_t indiceTokenActual;

    // LECTURA DE CARACTERES
    bool isAtEnd() const;
    char peek() const;
    char peekNext() const;
    char advance();

    // CLASIFICACIÓN DE CARACTERES
    bool esLetra(char c) const;
    bool esDigito(char c) const;
    bool esEspacio(char c) const;
    bool esSimbolo(char c) const;
    bool esCaracterPalabra(char c) const;
    bool esLimiteLexema(char c) const;

    // Caracteres permitidos dentro de cadenas.
    bool esCaracterPermitidoEnCadena(char c) const;

    // Símbolos que cortan una cadena sin cerrar sin consumir el símbolo.
    bool esCorteEstructuralDeCadena(char c) const;

    ClaseEntrada clasificarEntrada(char c) const;

    // CREACIÓN DE TOKENS Y ERRORES
    Token crearToken(const std::string& lexema, TokenType tipo, int linea, int columna);

    Token crearErrorToken(const std::string& lexema,
                          const std::string& descripcion,
                          int linea,
                          int columna,
                          const std::string& gravedad = "ERROR");

    // Registra error léxico sin crear token UNKNOWN.
    // Se usa para errores recuperables dentro de cadenas.
    void registrarErrorLexico(const std::string& lexema,
                              const std::string& descripcion,
                              int linea,
                              int columna,
                              const std::string& gravedad = "ERROR");

    // IDENTIFICACIÓN DE TOKENS
    TokenType identificarPalabra(const std::string& lexema) const;
    TokenType tipoSimbolo(char c) const;

    // VALIDACIÓN DE FECHA
    bool esFechaValida(const std::string& fecha) const;
    bool esBisiesto(int anio) const;

    // RECUPERACIÓN DE ERRORES
    void consumirRestoLexemaInvalido(std::string& buffer);

    // ANÁLISIS COMPLETO
    void analizarTodo();

public:
    LexicalAnalyzer(const std::string& input, ErrorManager& errorManager);

    Token nextToken();
    std::vector<Token> analyzeAll();
    std::vector<Token> obtenerTokens() const;
};

#endif