#include "LexicalAnalyzer.h"
#include <cctype>

LexicalAnalyzer::LexicalAnalyzer(const std::string& input, ErrorManager* errorManager)
    : input(input),
    pos(0),
    linea(1),
    columna(1),
    errorManager(errorManager),
    analizadoCompleto(false),
    indiceTokenActual(0) {
}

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
    char c = input[pos++];

    if (c == '\n') {
        linea++;
        columna = 1;
    } else {
        columna++;
    }

    return c;
}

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

bool LexicalAnalyzer::esCaracterIdentificador(char c) const {
    return std::isalnum(static_cast<unsigned char>(c)) != 0 ||
           c == '_' || c == '-' || c == '+';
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

Token LexicalAnalyzer::crearToken(const std::string& lexema, TokenType tipo, int lin, int col) {
    Token t(lexema, tipo, lin, col);
    tokens.push_back(t);
    return t;
}

Token LexicalAnalyzer::crearErrorToken(
    const std::string& lexema,
    const std::string& tipoError,
    const std::string& descripcion,
    int lin,
    int col,
    const std::string& gravedad
    ) {
    errorManager->agregarError(lexema, tipoError, descripcion, lin, col, gravedad);
    Token t(lexema, TokenType::ERROR, lin, col);
    tokens.push_back(t);
    return t;
}

TokenType LexicalAnalyzer::tipoSimbolo(char c) const {
    switch (c) {
    case '{': return TokenType::LLAVE_ABRE;
    case '}': return TokenType::LLAVE_CIERRA;
    case '[': return TokenType::CORCHETE_ABRE;
    case ']': return TokenType::CORCHETE_CIERRA;
    case ':': return TokenType::DOS_PUNTOS;
    case ',': return TokenType::COMA;
    case ';': return TokenType::PUNTO_Y_COMA;
    default:  return TokenType::ERROR;
    }
}

bool LexicalAnalyzer::esFechaValida(const std::string& fecha) const {
    if (fecha.size() != 10) return false;
    if (fecha[4] != '-' || fecha[7] != '-') return false;

    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (!std::isdigit(static_cast<unsigned char>(fecha[i]))) return false;
    }

    int mes = std::stoi(fecha.substr(5, 2));
    int dia = std::stoi(fecha.substr(8, 2));

    if (mes < 1 || mes > 12) return false;
    if (dia < 1 || dia > 31) return false;

    return true;
}

bool LexicalAnalyzer::esHoraValida(const std::string& hora) const {
    if (hora.size() != 5) return false;
    if (hora[2] != ':') return false;

    for (int i = 0; i < 5; i++) {
        if (i == 2) continue;
        if (!std::isdigit(static_cast<unsigned char>(hora[i]))) return false;
    }

    int h = std::stoi(hora.substr(0, 2));
    int m = std::stoi(hora.substr(3, 2));

    if (h < 0 || h > 23) return false;
    if (m < 0 || m > 59) return false;

    return true;
}

bool LexicalAnalyzer::esTipoSangreValido(const std::string& valor) const {
    return valor == "O+" || valor == "O-" ||
           valor == "A+" || valor == "A-" ||
           valor == "B+" || valor == "B-" ||
           valor == "AB+" || valor == "AB-";
}

bool LexicalAnalyzer::esEspecialidadValida(const std::string& valor) const {
    return valor == "CARDIOLOGIA" ||
           valor == "NEUROLOGIA" ||
           valor == "PEDIATRIA" ||
           valor == "CIRUGIA" ||
           valor == "MEDICINA_GENERAL" ||
           valor == "ONCOLOGIA";
}

bool LexicalAnalyzer::esDosisValida(const std::string& valor) const {
    return valor == "DIARIA" ||
           valor == "CADA_8_HORAS" ||
           valor == "CADA_12_HORAS" ||
           valor == "SEMANAL";
}

bool LexicalAnalyzer::esIDValido(const std::string& valor) const {
    size_t guion = valor.find('-');
    if (guion == std::string::npos || guion == 0 || guion == valor.size() - 1) {
        return false;
    }

    for (size_t i = 0; i < guion; i++) {
        if (!std::isalpha(static_cast<unsigned char>(valor[i]))) return false;
    }

    for (size_t i = guion + 1; i < valor.size(); i++) {
        if (!std::isdigit(static_cast<unsigned char>(valor[i]))) return false;
    }

    return true;
}

TokenType LexicalAnalyzer::identificarPalabra(const std::string& lexema) const {
    if (lexema == "HOSPITAL") return TokenType::HOSPITAL;
    if (lexema == "PACIENTES") return TokenType::PACIENTES;
    if (lexema == "MEDICOS") return TokenType::MEDICOS;
    if (lexema == "CITAS") return TokenType::CITAS;
    if (lexema == "DIAGNOSTICOS") return TokenType::DIAGNOSTICOS;

    if (lexema == "paciente") return TokenType::PACIENTE;
    if (lexema == "medico") return TokenType::MEDICO;
    if (lexema == "cita") return TokenType::CITA;
    if (lexema == "diagnostico") return TokenType::DIAGNOSTICO;

    if (lexema == "edad") return TokenType::EDAD;
    if (lexema == "tipo_sangre") return TokenType::TIPO_SANGRE;
    if (lexema == "habitacion") return TokenType::HABITACION;
    if (lexema == "especialidad") return TokenType::ESPECIALIDAD_CAMPO;
    if (lexema == "codigo") return TokenType::CODIGO;
    if (lexema == "fecha") return TokenType::FECHA_CAMPO;
    if (lexema == "hora") return TokenType::HORA_CAMPO;
    if (lexema == "condicion") return TokenType::CONDICION;
    if (lexema == "medicamento") return TokenType::MEDICAMENTO;
    if (lexema == "dosis") return TokenType::DOSIS_CAMPO;

    if (esEspecialidadValida(lexema)) return TokenType::ESPECIALIDAD;
    if (esDosisValida(lexema)) return TokenType::DOSIS;
    if (esTipoSangreValido(lexema)) return TokenType::TIPO_SANGRE_LITERAL;
    if (esIDValido(lexema)) return TokenType::ID;

    return TokenType::IDENTIFICADOR;
}

void LexicalAnalyzer::analizarTodo() {
    if (analizadoCompleto) return;

    while (!isAtEnd()) {
        char c = peek();
        ClaseEntrada clase = clasificarEntrada(c);

        int lineaInicio = linea;
        int columnaInicio = columna;

        if (clase == ClaseEntrada::BLANCO) {
            advance();
            continue;
        }

        if (clase == ClaseEntrada::SIMBOLO || clase == ClaseEntrada::DOS_PUNTOS) {
            char simbolo = advance();
            crearToken(std::string(1, simbolo), tipoSimbolo(simbolo), lineaInicio, columnaInicio);
            continue;
        }

        if (clase == ClaseEntrada::COMILLA) {
            Estado estado = Estado::S1;
            std::string buffer;
            advance();

            bool cerrada = false;

            while (!isAtEnd()) {
                char x = peek();
                ClaseEntrada claseInterna = clasificarEntrada(x);

                if (estado == Estado::S1) {
                    if (claseInterna == ClaseEntrada::COMILLA) {
                        advance();
                        cerrada = true;
                        break;
                    } else if (x == '\n' || x == '\0') {
                        break;
                    } else {
                        buffer += advance();
                    }
                }
            }

            if (!cerrada) {
                crearErrorToken(
                    buffer,
                    "Cadena sin cerrar",
                    "No se encontró la comilla de cierre de la cadena.",
                    lineaInicio,
                    columnaInicio,
                    "CRITICO"
                    );
                continue;
            }

            if (esTipoSangreValido(buffer)) {
                crearToken(buffer, TokenType::TIPO_SANGRE_LITERAL, lineaInicio, columnaInicio);
            } else if (esEspecialidadValida(buffer)) {
                crearToken(buffer, TokenType::ESPECIALIDAD, lineaInicio, columnaInicio);
            } else if (esDosisValida(buffer)) {
                crearToken(buffer, TokenType::DOSIS, lineaInicio, columnaInicio);
            } else if (esIDValido(buffer)) {
                crearToken(buffer, TokenType::ID, lineaInicio, columnaInicio);
            } else {
                crearToken(buffer, TokenType::CADENA, lineaInicio, columnaInicio);
            }

            continue;
        }

        if (clase == ClaseEntrada::LETRA) {
            std::string buffer;
            Estado estado = Estado::S0;

            while (!isAtEnd()) {
                char x = peek();
                ClaseEntrada claseInterna = clasificarEntrada(x);

                if (claseInterna == ClaseEntrada::LETRA ||
                    claseInterna == ClaseEntrada::DIGITO ||
                    x == '_' || x == '-' || x == '+') {
                    buffer += advance();
                } else {
                    break;
                }
            }

            TokenType tipo = identificarPalabra(buffer);
            crearToken(buffer, tipo, lineaInicio, columnaInicio);
            continue;
        }

        // AFD numérico: entero / fecha / hora
        if (clase == ClaseEntrada::DIGITO) {
            std::string buffer;
            Estado estado = Estado::S2;

            buffer += advance();

            while (!isAtEnd()) {
                char x = peek();
                ClaseEntrada ce = clasificarEntrada(x);

                switch (estado) {
                case Estado::S2:
                    if (ce == ClaseEntrada::DIGITO) {
                        buffer += advance();
                        estado = Estado::S3;
                    } else {
                        goto fin_numero;
                    }
                    break;

                case Estado::S3:
                    if (ce == ClaseEntrada::DIGITO) {
                        buffer += advance();
                        estado = Estado::S4;
                    } else if (ce == ClaseEntrada::DOS_PUNTOS) {
                        buffer += advance();
                        estado = Estado::S7;
                    } else {
                        goto fin_numero;
                    }
                    break;

                case Estado::S4:
                    if (ce == ClaseEntrada::DIGITO) {
                        buffer += advance();
                        estado = Estado::S5;
                    } else {
                        goto fin_numero;
                    }
                    break;

                case Estado::S5:
                    if (ce == ClaseEntrada::GUION) {
                        buffer += advance();
                        estado = Estado::S6;
                    } else {
                        goto fin_numero;
                    }
                    break;

                case Estado::S6:
                    if (ce == ClaseEntrada::DIGITO) {
                        buffer += advance();
                        estado = Estado::S8;
                    } else {
                        goto fin_numero;
                    }
                    break;

                case Estado::S7:
                    if (ce == ClaseEntrada::DIGITO) {
                        buffer += advance();
                        estado = Estado::S9;
                    } else {
                        goto fin_numero;
                    }
                    break;

                case Estado::S8:
                    if (ce == ClaseEntrada::DIGITO) {
                        buffer += advance();
                        estado = Estado::S10;
                    } else {
                        goto fin_numero;
                    }
                    break;

                case Estado::S9:
                    if (ce == ClaseEntrada::DIGITO) {
                        buffer += advance();
                        estado = Estado::S3;
                    } else {
                        goto fin_numero;
                    }
                    break;

                case Estado::S10:
                    if (ce == ClaseEntrada::GUION) {
                        buffer += advance();
                        estado = Estado::S11;
                    } else {
                        goto fin_numero;
                    }
                    break;

                case Estado::S11:
                    if (ce == ClaseEntrada::DIGITO) {
                        buffer += advance();
                        estado = Estado::S12;
                    } else {
                        goto fin_numero;
                    }
                    break;

                case Estado::S12:
                    if (ce == ClaseEntrada::DIGITO) {
                        buffer += advance();
                        estado = Estado::S2;
                    } else {
                        goto fin_numero;
                    }
                    break;

                default:
                    goto fin_numero;
                }
            }

        fin_numero:
        {
            if (!isAtEnd() && esCaracterIdentificador(peek())) {
                while (!isAtEnd() && esCaracterIdentificador(peek())) {
                    buffer += advance();
                }

                crearErrorToken(
                    buffer,
                    "Numero invalido",
                    "El valor numerico contiene caracteres no permitidos. Debe ser un entero puro, fecha valida o hora valida.",
                    lineaInicio,
                    columnaInicio,
                    "ERROR"
                    );
                continue;
            }

            bool tieneGuion = buffer.find('-') != std::string::npos;
            bool tieneDosPuntos = buffer.find(':') != std::string::npos;

            if (tieneGuion && !tieneDosPuntos) {
                if (esFechaValida(buffer)) {
                    crearToken(buffer, TokenType::FECHA, lineaInicio, columnaInicio);
                } else {
                    crearErrorToken(
                        buffer,
                        "Fecha invalida",
                        "Formato esperado: AAAA-MM-DD con mes entre 01 y 12 y día entre 01 y 31.",
                        lineaInicio,
                        columnaInicio,
                        "ERROR"
                        );
                }
            } else if (tieneDosPuntos && !tieneGuion) {
                if (esHoraValida(buffer)) {
                    crearToken(buffer, TokenType::HORA, lineaInicio, columnaInicio);
                } else {
                    crearErrorToken(
                        buffer,
                        "Hora fuera de rango",
                        "Formato esperado: HH:MM entre 00:00 y 23:59.",
                        lineaInicio,
                        columnaInicio,
                        "ERROR"
                        );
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
                    crearToken(buffer, TokenType::ENTERO, lineaInicio, columnaInicio);
                } else {
                    crearErrorToken(
                        buffer,
                        "Numero invalido",
                        "El lexema numérico no coincide con entero, fecha ni hora válidos.",
                        lineaInicio,
                        columnaInicio,
                        "ERROR"
                        );
                }
            }
        }

            continue;
        }

        std::string ilegal(1, advance());
        crearErrorToken(
            ilegal,
            "Caracter ilegal",
            "El carácter no pertenece al alfabeto válido del lenguaje.",
            lineaInicio,
            columnaInicio,
            "ERROR"
            );
    }

    crearToken("", TokenType::FIN_ARCHIVO, linea, columna);
    analizadoCompleto = true;
}

Token LexicalAnalyzer::nextToken() {
    if (!analizadoCompleto) {
        analizarTodo();
    }

    if (indiceTokenActual < tokens.size()) {
        return tokens[indiceTokenActual++];
    }

    return Token("", TokenType::FIN_ARCHIVO, linea, columna);
}

std::vector<Token> LexicalAnalyzer::obtenerTokens() const {
    return tokens;
}