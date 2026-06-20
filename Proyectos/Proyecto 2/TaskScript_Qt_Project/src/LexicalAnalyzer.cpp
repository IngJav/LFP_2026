#include "LexicalAnalyzer.h"

#include <cctype>
#include <string>

// CONSTRUCTOR
LexicalAnalyzer::LexicalAnalyzer(const std::string& input, ErrorManager& errorManager)
    : input(input),
    pos(0),
    linea(1),
    columna(1),
    contadorToken(1),
    errorManager(errorManager),
    analizadoCompleto(false),
    indiceTokenActual(0) {
}

// LECTURA DE CARACTERES
bool LexicalAnalyzer::isAtEnd() const {
    return pos >= input.size();
}

char LexicalAnalyzer::peek() const {
    if (isAtEnd()) return '\0';
    return input[pos];
}

char LexicalAnalyzer::peekNext() const {
    if (pos + 1 >= input.size()) return '\0';
    return input[pos + 1];
}

char LexicalAnalyzer::advance() {
    if (isAtEnd()) return '\0';

    char c = input[pos++];

    if (c == '\n') {
        linea++;
        columna = 1;
    } else {
        columna++;
    }

    return c;
}

// CLASIFICACIÓN DE CARACTERES
bool LexicalAnalyzer::esLetra(char c) const {
    return std::isalpha(static_cast<unsigned char>(c)) != 0 || c == '_';
}

bool LexicalAnalyzer::esDigito(char c) const {
    return std::isdigit(static_cast<unsigned char>(c)) != 0;
}

bool LexicalAnalyzer::esEspacio(char c) const {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

bool LexicalAnalyzer::esSimbolo(char c) const {
    return c == '{' || c == '}' ||
           c == '[' || c == ']' ||
           c == ':' || c == ',' ||
           c == ';';
}

bool LexicalAnalyzer::esCaracterPalabra(char c) const {
    return std::isalnum(static_cast<unsigned char>(c)) != 0 || c == '_';
}

bool LexicalAnalyzer::esLimiteLexema(char c) const {
    return c == '\0' || esEspacio(c) || esSimbolo(c) || c == '"';
}

bool LexicalAnalyzer::esCaracterPermitidoEnCadena(char c) const {
    unsigned char uc = static_cast<unsigned char>(c);

    // Letras, números y guion bajo.
    if (std::isalnum(uc) || c == '_') {
        return true;
    }

    // Espacios permitidos dentro de cadenas.
    if (c == ' ' || c == '\t') {
        return true;
    }

    // Guion permitido en textos simples.
    if (c == '-') {
        return true;
    }

    // Caracteres extendidos para aceptar nombres como María, Diseño, etc.
    if (uc >= 128) {
        return true;
    }

    // Todo lo demás se considera no permitido dentro de cadena.
    return false;
}

bool LexicalAnalyzer::esCorteEstructuralDeCadena(char c) const {
    // Estos símbolos no se consumen si la cadena no se cerró.
    // Permiten que el parser pueda seguir reconociendo la estructura.
    return c == '{' ||
           c == '}' ||
           c == '[' ||
           c == ']' ||
           c == ':' ||
           c == ',' ||
           c == ';';
}

LexicalAnalyzer::ClaseEntrada LexicalAnalyzer::clasificarEntrada(char c) const {
    if (c == '\0') return ClaseEntrada::FIN;
    if (esLetra(c)) return ClaseEntrada::LETRA;
    if (esDigito(c)) return ClaseEntrada::DIGITO;
    if (c == '-') return ClaseEntrada::GUION;
    if (c == ':') return ClaseEntrada::DOS_PUNTOS;
    if (c == '"') return ClaseEntrada::COMILLA;
    if (esSimbolo(c)) return ClaseEntrada::SIMBOLO;
    if (esEspacio(c)) return ClaseEntrada::BLANCO;
    return ClaseEntrada::OTRO;
}

// CREACIÓN DE TOKENS Y ERRORES
Token LexicalAnalyzer::crearToken(const std::string& lexema, TokenType tipo, int lin, int col) {
    Token t(contadorToken++, lexema, tipo, lin, col);
    tokens.push_back(t);
    return t;
}

Token LexicalAnalyzer::crearErrorToken(const std::string& lexema,
                                       const std::string& descripcion,
                                       int lin,
                                       int col,
                                       const std::string& gravedad) {
    errorManager.addLexicalError(
        lexema,
        descripcion,
        lin,
        col,
        gravedad
        );

    Token t(contadorToken++, lexema, TokenType::UNKNOWN, lin, col);
    tokens.push_back(t);
    return t;
}

void LexicalAnalyzer::registrarErrorLexico(const std::string& lexema,
                                           const std::string& descripcion,
                                           int lin,
                                           int col,
                                           const std::string& gravedad) {
    errorManager.addLexicalError(
        lexema,
        descripcion,
        lin,
        col,
        gravedad
        );
}

// IDENTIFICACIÓN DE PALABRAS Y SÍMBOLOS
TokenType LexicalAnalyzer::tipoSimbolo(char c) const {
    switch (c) {
    case '{': return TokenType::LBRACE;
    case '}': return TokenType::RBRACE;
    case '[': return TokenType::LBRACKET;
    case ']': return TokenType::RBRACKET;
    case ':': return TokenType::COLON;
    case ',': return TokenType::COMMA;
    case ';': return TokenType::SEMICOLON;
    default:  return TokenType::UNKNOWN;
    }
}

TokenType LexicalAnalyzer::identificarPalabra(const std::string& lexema) const {
    if (lexema == "TABLERO") return TokenType::TABLERO;
    if (lexema == "COLUMNA") return TokenType::COLUMNA;

    if (lexema == "tarea") return TokenType::TAREA;
    if (lexema == "prioridad") return TokenType::PRIORIDAD;
    if (lexema == "responsable") return TokenType::RESPONSABLE;
    if (lexema == "fecha_limite") return TokenType::FECHA_LIMITE;

    if (lexema == "ALTA") return TokenType::ALTA;
    if (lexema == "MEDIA") return TokenType::MEDIA;
    if (lexema == "BAJA") return TokenType::BAJA;

    return TokenType::UNKNOWN;
}

// VALIDACIÓN DE FECHAS
bool LexicalAnalyzer::esBisiesto(int anio) const {
    return (anio % 400 == 0) || (anio % 4 == 0 && anio % 100 != 0);
}

bool LexicalAnalyzer::esFechaValida(const std::string& fecha) const {
    if (fecha.size() != 10) return false;
    if (fecha[4] != '-' || fecha[7] != '-') return false;

    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;

        if (!std::isdigit(static_cast<unsigned char>(fecha[i]))) {
            return false;
        }
    }

    int anio = std::stoi(fecha.substr(0, 4));
    int mes = std::stoi(fecha.substr(5, 2));
    int dia = std::stoi(fecha.substr(8, 2));

    if (anio < 1) return false;
    if (mes < 1 || mes > 12) return false;
    if (dia < 1) return false;

    int diasPorMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (mes == 2 && esBisiesto(anio)) {
        return dia <= 29;
    }

    return dia <= diasPorMes[mes - 1];
}

// RECUPERACIÓN DE ERRORES
void LexicalAnalyzer::consumirRestoLexemaInvalido(std::string& buffer) {
    while (!isAtEnd() && !esLimiteLexema(peek())) {
        buffer += advance();
    }
}

// ANÁLISIS COMPLETO
void LexicalAnalyzer::analizarTodo() {
    if (analizadoCompleto) return;

    while (!isAtEnd()) {
        char c = peek();
        ClaseEntrada clase = clasificarEntrada(c);

        int lineaInicio = linea;
        int columnaInicio = columna;

        // BLANCOS
        if (clase == ClaseEntrada::BLANCO) {
            advance();
            continue;
        }

        // SÍMBOLOS DIRECTOS
        if (clase == ClaseEntrada::SIMBOLO || clase == ClaseEntrada::DOS_PUNTOS) {
            char simbolo = advance();
            crearToken(std::string(1, simbolo), tipoSimbolo(simbolo), lineaInicio, columnaInicio);
            continue;
        }

        // CADENAS
        // Reconoce textos entre comillas dobles.
        // Si una cadena no se cierra, se registra error,
        // pero se crea un STRING de recuperación para evitar cascada.
        if (clase == ClaseEntrada::COMILLA) {
            Estado estado = Estado::S1;
            std::string buffer;

            // Se conserva la comilla inicial.
            buffer += advance();

            bool cerrada = false;

            while (!isAtEnd()) {
                char x = peek();

                if (estado == Estado::S1) {
                    // Cierre correcto.
                    if (x == '"') {
                        buffer += advance();
                        cerrada = true;
                        break;
                    }

                    // Fin de línea o fin de archivo antes de cerrar.
                    if (x == '\n' || x == '\0') {
                        break;
                    }

                    // Si aparece un símbolo estructural antes de cerrar,
                    // se corta la cadena pero NO se consume el símbolo.
                    // Ejemplo: TABLERO "ErrorCadena {
                    if (esCorteEstructuralDeCadena(x)) {
                        break;
                    }

                    // Caracteres no permitidos dentro de cadena.
                    // Ejemplo: "Tarea@" o "Tarea#1"
                    if (!esCaracterPermitidoEnCadena(x)) {
                        std::string invalido(1, x);

                        registrarErrorLexico(
                            invalido,
                            "Carácter no permitido dentro de cadena '" + invalido + "'.",
                            linea,
                            columna,
                            "ERROR"
                            );
                    }

                    buffer += advance();
                }
            }

            if (!cerrada) {
                registrarErrorLexico(
                    buffer,
                    "Cadena no cerrada. Se esperaba comilla doble de cierre.",
                    lineaInicio,
                    columnaInicio,
                    "ERROR"
                    );

                // Token de recuperación:
                // No se crea UNKNOWN para evitar errores sintácticos en cascada.
                crearToken(buffer, TokenType::STRING, lineaInicio, columnaInicio);
            } else {
                crearToken(buffer, TokenType::STRING, lineaInicio, columnaInicio);
            }

            continue;
        }

        // PALABRAS RESERVADAS
        if (clase == ClaseEntrada::LETRA) {
            std::string buffer;

            while (!isAtEnd() && esCaracterPalabra(peek())) {
                buffer += advance();
            }

            // Si después de una palabra viene algo pegado y no es límite,
            // se consume todo como lexema inválido.
            if (!isAtEnd() && !esLimiteLexema(peek())) {
                consumirRestoLexemaInvalido(buffer);

                crearErrorToken(
                    buffer,
                    "Identificador inválido o palabra reservada no reconocida.",
                    lineaInicio,
                    columnaInicio,
                    "ERROR"
                    );

                continue;
            }

            TokenType tipo = identificarPalabra(buffer);

            if (tipo == TokenType::UNKNOWN) {
                crearErrorToken(
                    buffer,
                    "Palabra reservada no reconocida: '" + buffer + "'.",
                    lineaInicio,
                    columnaInicio,
                    "ERROR"
                    );
            } else {
                crearToken(buffer, tipo, lineaInicio, columnaInicio);
            }

            continue;
        }

        // AFD NUMÉRICO: ENTERO O FECHA
        if (clase == ClaseEntrada::DIGITO) {
            std::string buffer;
            Estado estado = Estado::S2;
            int cantidadDigitosIniciales = 0;
            bool invalido = false;

            buffer += advance();
            cantidadDigitosIniciales = 1;

            while (!isAtEnd()) {
                char x = peek();
                ClaseEntrada ce = clasificarEntrada(x);

                switch (estado) {
                case Estado::S2:
                    if (ce == ClaseEntrada::DIGITO) {
                        buffer += advance();
                        cantidadDigitosIniciales++;
                        estado = Estado::S3;
                    } else if (esLimiteLexema(x)) {
                        goto fin_numero;
                    } else {
                        buffer += advance();
                        consumirRestoLexemaInvalido(buffer);
                        invalido = true;
                        goto fin_numero;
                    }
                    break;

                case Estado::S3:
                    if (ce == ClaseEntrada::DIGITO) {
                        buffer += advance();
                        cantidadDigitosIniciales++;
                        estado = Estado::S4;
                    } else if (esLimiteLexema(x)) {
                        goto fin_numero;
                    } else {
                        buffer += advance();
                        consumirRestoLexemaInvalido(buffer);
                        invalido = true;
                        goto fin_numero;
                    }
                    break;

                case Estado::S4:
                    if (ce == ClaseEntrada::DIGITO) {
                        buffer += advance();
                        cantidadDigitosIniciales++;
                        estado = Estado::S5;
                    } else if (esLimiteLexema(x)) {
                        goto fin_numero;
                    } else {
                        buffer += advance();
                        consumirRestoLexemaInvalido(buffer);
                        invalido = true;
                        goto fin_numero;
                    }
                    break;

                case Estado::S5:
                    if (ce == ClaseEntrada::DIGITO) {
                        buffer += advance();
                        cantidadDigitosIniciales++;
                    } else if (ce == ClaseEntrada::GUION && cantidadDigitosIniciales == 4) {
                        buffer += advance();
                        estado = Estado::S6;
                    } else if (esLimiteLexema(x)) {
                        goto fin_numero;
                    } else {
                        buffer += advance();
                        consumirRestoLexemaInvalido(buffer);
                        invalido = true;
                        goto fin_numero;
                    }
                    break;

                case Estado::S6:
                    if (ce == ClaseEntrada::DIGITO) {
                        buffer += advance();
                        estado = Estado::S7;
                    } else {
                        if (!esLimiteLexema(x)) {
                            buffer += advance();
                            consumirRestoLexemaInvalido(buffer);
                        }
                        invalido = true;
                        goto fin_numero;
                    }
                    break;

                case Estado::S7:
                    if (ce == ClaseEntrada::DIGITO) {
                        buffer += advance();
                        estado = Estado::S8;
                    } else {
                        if (!esLimiteLexema(x)) {
                            buffer += advance();
                            consumirRestoLexemaInvalido(buffer);
                        }
                        invalido = true;
                        goto fin_numero;
                    }
                    break;

                case Estado::S8:
                    if (ce == ClaseEntrada::GUION) {
                        buffer += advance();
                        estado = Estado::S9;
                    } else {
                        if (!esLimiteLexema(x)) {
                            buffer += advance();
                            consumirRestoLexemaInvalido(buffer);
                        }
                        invalido = true;
                        goto fin_numero;
                    }
                    break;

                case Estado::S9:
                    if (ce == ClaseEntrada::DIGITO) {
                        buffer += advance();
                        estado = Estado::S10;
                    } else {
                        if (!esLimiteLexema(x)) {
                            buffer += advance();
                            consumirRestoLexemaInvalido(buffer);
                        }
                        invalido = true;
                        goto fin_numero;
                    }
                    break;

                case Estado::S10:
                    if (ce == ClaseEntrada::DIGITO) {
                        buffer += advance();
                        estado = Estado::S11;
                    } else {
                        if (!esLimiteLexema(x)) {
                            buffer += advance();
                            consumirRestoLexemaInvalido(buffer);
                        }
                        invalido = true;
                        goto fin_numero;
                    }
                    break;

                case Estado::S11:
                    estado = Estado::S12;
                    break;

                case Estado::S12:
                    if (esLimiteLexema(x)) {
                        goto fin_numero;
                    } else {
                        buffer += advance();
                        consumirRestoLexemaInvalido(buffer);
                        invalido = true;
                        goto fin_numero;
                    }
                    break;

                default:
                    invalido = true;
                    goto fin_numero;
                }
            }

        fin_numero:
        {
            bool tieneGuion = buffer.find('-') != std::string::npos;

            if (invalido) {
                bool pareceFecha = buffer.find('-') != std::string::npos;

                registrarErrorLexico(
                    buffer,
                    "Número o fecha inválida. El lexema no coincide con ENTERO ni con FECHA AAAA-MM-DD.",
                    lineaInicio,
                    columnaInicio,
                    "ERROR"
                    );

                if (pareceFecha) {
                    // Recuperación:
                    // Si parece fecha, se entrega como DATE para que el parser
                    // pueda continuar con fecha_limite y no genere errores en cascada.
                    crearToken(buffer, TokenType::DATE, lineaInicio, columnaInicio);
                } else {
                    // Si no parece fecha, sí queda como UNKNOWN.
                    crearToken(buffer, TokenType::UNKNOWN, lineaInicio, columnaInicio);
                }

            } else if (tieneGuion) {
                if (esFechaValida(buffer)) {
                    crearToken(buffer, TokenType::DATE, lineaInicio, columnaInicio);
                } else {
                    registrarErrorLexico(
                        buffer,
                        "Fecha inválida. Se esperaba formato AAAA-MM-DD con mes y día válidos.",
                        lineaInicio,
                        columnaInicio,
                        "ERROR"
                        );

                    // Recuperación:
                    // Aunque la fecha sea inválida, se genera DATE para que el parser
                    // reconozca que sí venía un valor para fecha_limite.
                    // Luego SyntaxAnalyzer decide no guardarla ni mostrarla.
                    crearToken(buffer, TokenType::DATE, lineaInicio, columnaInicio);
                }

            } else {
                bool soloDigitos = true;

                for (char ch : buffer) {
                    if (!std::isdigit(static_cast<unsigned char>(ch))) {
                        soloDigitos = false;
                        break;
                    }
                }

                if (soloDigitos) {
                    crearToken(buffer, TokenType::INTEGER, lineaInicio, columnaInicio);
                } else {
                    crearErrorToken(
                        buffer,
                        "Número inválido. El lexema no corresponde a un entero positivo válido.",
                        lineaInicio,
                        columnaInicio,
                        "ERROR"
                        );
                }
            }
        }

            continue;
        }

        // CARÁCTER NO RECONOCIDO
        std::string ilegal(1, advance());

        crearErrorToken(
            ilegal,
            "Carácter no reconocido '" + ilegal + "'.",
            lineaInicio,
            columnaInicio,
            "ERROR"
            );
    }

    crearToken("EOF", TokenType::END_OF_FILE, linea, columna);
    analizadoCompleto = true;
}

// API PÚBLICA
Token LexicalAnalyzer::nextToken() {
    if (!analizadoCompleto) {
        analizarTodo();
    }

    if (indiceTokenActual < tokens.size()) {
        return tokens[indiceTokenActual++];
    }

    return Token(contadorToken, "EOF", TokenType::END_OF_FILE, linea, columna);
}

std::vector<Token> LexicalAnalyzer::analyzeAll() {
    if (!analizadoCompleto) {
        analizarTodo();
    }

    return tokens;
}

std::vector<Token> LexicalAnalyzer::obtenerTokens() const {
    return tokens;
}