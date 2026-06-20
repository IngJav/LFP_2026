#include "ParserBasico.h"
#include <sstream>
#include <set>

using namespace std;

namespace {
bool esTipoSangreValido(const string& valor) {
    static const set<string> validos = {
        "O+", "O-", "A+", "A-", "B+", "B-", "AB+", "AB-"
    };
    return validos.count(valor) > 0;
}

bool esEspecialidadValida(const string& valor) {
    static const set<string> validas = {
        "CARDIOLOGIA",
        "NEUROLOGIA",
        "PEDIATRIA",
        "CIRUGIA",
        "MEDICINA_GENERAL",
        "ONCOLOGIA"
    };
    return validas.count(valor) > 0;
}

bool esDosisValida(const string& valor) {
    static const set<string> validas = {
        "DIARIA",
        "CADA_8_HORAS",
        "CADA_12_HORAS",
        "SEMANAL"
    };
    return validas.count(valor) > 0;
}

bool esLimiteDeRegistro(const Token& t) {
    return t.tipo == TokenType::COMA ||
           t.tipo == TokenType::LLAVE_CIERRA ||
           t.tipo == TokenType::PUNTO_Y_COMA ||
           t.tipo == TokenType::FIN_ARCHIVO;
}

bool esCierreDeAtributos(const Token& t) {
    return t.tipo == TokenType::CORCHETE_CIERRA ||
           t.tipo == TokenType::COMA ||
           t.tipo == TokenType::LLAVE_CIERRA ||
           t.tipo == TokenType::PUNTO_Y_COMA ||
           t.tipo == TokenType::FIN_ARCHIVO;
}

void sincronizarHastaFinDeRegistro(vector<Token>& tokens, size_t& pos) {
    while (pos < tokens.size()) {
        Token t = tokens[pos];
        if (esLimiteDeRegistro(t)) return;
        pos++;
    }
}

void sincronizarHastaCierreDeAtributos(vector<Token>& tokens, size_t& pos) {
    while (pos < tokens.size()) {
        Token t = tokens[pos];
        if (esCierreDeAtributos(t)) return;
        pos++;
    }
}
}

ParserBasico::ParserBasico(const std::vector<Token>& tokens, ErrorManager* errorManager)
    : tokens(tokens), pos(0), errorManager(errorManager) {
}

bool ParserBasico::isAtEnd() const {
    return pos >= tokens.size() || tokens[pos].tipo == TokenType::FIN_ARCHIVO;
}

Token ParserBasico::peek() const {
    if (pos < tokens.size()) return tokens[pos];
    return Token("", TokenType::FIN_ARCHIVO, -1, -1);
}

Token ParserBasico::previous() const {
    if (pos == 0) return Token("", TokenType::FIN_ARCHIVO, -1, -1);
    return tokens[pos - 1];
}

Token ParserBasico::advance() {
    if (!isAtEnd()) pos++;
    return previous();
}

bool ParserBasico::check(TokenType tipo) const {
    if (isAtEnd()) return false;
    return peek().tipo == tipo;
}

bool ParserBasico::checkLexema(const std::string& lexema) const {
    if (isAtEnd()) return false;
    return peek().lexema == lexema;
}

bool ParserBasico::match(TokenType tipo) {
    if (check(tipo)) {
        advance();
        return true;
    }
    return false;
}

bool ParserBasico::matchLexema(const std::string& lexema) {
    if (checkLexema(lexema)) {
        advance();
        return true;
    }
    return false;
}

bool ParserBasico::consumir(TokenType tipo, const std::string& descripcionError) {
    if (check(tipo)) {
        advance();
        return true;
    }
    reportarErrorActual("Error sintactico", descripcionError);
    return false;
}

bool ParserBasico::consumirLexema(const std::string& lexema, const std::string& descripcionError) {
    if (checkLexema(lexema)) {
        advance();
        return true;
    }
    reportarErrorActual("Error sintactico", descripcionError);
    return false;
}

void ParserBasico::reportarErrorActual(const std::string& tipo, const std::string& descripcion) {
    Token actual = peek();
    errorManager->agregarError(
        actual.lexema,
        tipo,
        descripcion,
        actual.linea,
        actual.columna,
        "ERROR"
        );
}

HospitalData ParserBasico::parsear() {
    HospitalData data;
    parseHospital(data);
    return data;
}

void ParserBasico::parseHospital(HospitalData& data) {
    if (!consumir(TokenType::HOSPITAL, "Se esperaba la palabra reservada HOSPITAL al inicio.")) {
        return;
    }

    if (check(TokenType::DOS_PUNTOS)) {
        advance();

        if (check(TokenType::CADENA)) {
            data.setNombreHospital(advance().lexema);
        } else {
            reportarErrorActual("Error sintactico", "Se esperaba el nombre del hospital como cadena.");
            if (!isAtEnd()) advance();
        }
    }

    consumir(TokenType::LLAVE_ABRE, "Se esperaba '{' despues de HOSPITAL.");

    while (!isAtEnd() && !check(TokenType::LLAVE_CIERRA)) {
        if (match(TokenType::PACIENTES)) {
            parseSeccionPacientes(data);
        } else if (match(TokenType::MEDICOS)) {
            parseSeccionMedicos(data);
        } else if (match(TokenType::CITAS)) {
            parseSeccionCitas(data);
        } else if (match(TokenType::DIAGNOSTICOS)) {
            parseSeccionDiagnosticos(data);
        } else {
            reportarErrorActual(
                "Error sintactico",
                "Se esperaba una seccion valida: PACIENTES, MEDICOS, CITAS o DIAGNOSTICOS."
                );
            advance();
        }
    }

    consumir(TokenType::LLAVE_CIERRA, "Se esperaba '}' para cerrar el bloque HOSPITAL.");

    if (check(TokenType::PUNTO_Y_COMA)) {
        advance();
    }
}

void ParserBasico::parseSeccionPacientes(HospitalData& data) {
    consumir(TokenType::LLAVE_ABRE, "Se esperaba '{' despues de PACIENTES.");

    while (!isAtEnd() && !check(TokenType::LLAVE_CIERRA)) {
        if (match(TokenType::PACIENTE)) {
            Paciente p = parsePaciente();
            data.agregarPaciente(p);

            if (check(TokenType::COMA)) {
                advance();
            }
        } else {
            reportarErrorActual("Error sintactico", "Se esperaba un registro de paciente.");
            advance();
        }
    }

    consumir(TokenType::LLAVE_CIERRA, "Se esperaba '}' para cerrar PACIENTES.");
    if (check(TokenType::PUNTO_Y_COMA)) {
        advance();
    }
}

void ParserBasico::parseSeccionMedicos(HospitalData& data) {
    consumir(TokenType::LLAVE_ABRE, "Se esperaba '{' despues de MEDICOS.");

    while (!isAtEnd() && !check(TokenType::LLAVE_CIERRA)) {
        if (match(TokenType::MEDICO)) {
            Medico m = parseMedico();
            data.agregarMedico(m);

            if (check(TokenType::COMA)) {
                advance();
            }
        } else {
            reportarErrorActual("Error sintactico", "Se esperaba un registro de medico.");
            advance();
        }
    }

    consumir(TokenType::LLAVE_CIERRA, "Se esperaba '}' para cerrar MEDICOS.");
    if (check(TokenType::PUNTO_Y_COMA)) {
        advance();
    }
}

void ParserBasico::parseSeccionCitas(HospitalData& data) {
    consumir(TokenType::LLAVE_ABRE, "Se esperaba '{' despues de CITAS.");

    while (!isAtEnd() && !check(TokenType::LLAVE_CIERRA)) {
        if (match(TokenType::CITA)) {
            Cita c = parseCita();
            data.agregarCita(c);

            if (check(TokenType::COMA)) {
                advance();
            }
        } else {
            reportarErrorActual("Error sintactico", "Se esperaba un registro de cita.");
            advance();
        }
    }

    consumir(TokenType::LLAVE_CIERRA, "Se esperaba '}' para cerrar CITAS.");
    if (check(TokenType::PUNTO_Y_COMA)) {
        advance();
    }
}

void ParserBasico::parseSeccionDiagnosticos(HospitalData& data) {
    consumir(TokenType::LLAVE_ABRE, "Se esperaba '{' despues de DIAGNOSTICOS.");

    while (!isAtEnd() && !check(TokenType::LLAVE_CIERRA)) {
        if (match(TokenType::DIAGNOSTICO)) {
            Diagnostico d = parseDiagnostico();
            data.agregarDiagnostico(d);

            if (check(TokenType::COMA)) {
                advance();
            }
        } else {
            reportarErrorActual("Error sintactico", "Se esperaba un registro de diagnostico.");
            advance();
        }
    }

    consumir(TokenType::LLAVE_CIERRA, "Se esperaba '}' para cerrar DIAGNOSTICOS.");
    if (check(TokenType::PUNTO_Y_COMA)) {
        advance();
    }
}

Paciente ParserBasico::parsePaciente() {
    string nombre = "";
    int edad = 0;
    string tipoSangre = "";
    int habitacion = 0;

    consumir(TokenType::DOS_PUNTOS, "Se esperaba ':' despues de paciente.");

    if (check(TokenType::CADENA)) {
        nombre = advance().lexema;
    } else {
        reportarErrorActual("Error sintactico", "Se esperaba el nombre del paciente como cadena.");
        if (!isAtEnd()) advance();
    }

    if (!consumir(TokenType::CORCHETE_ABRE, "Se esperaba '[' en los atributos del paciente.")) {
        sincronizarHastaFinDeRegistro(tokens, pos);
        return Paciente(nombre, edad, tipoSangre, habitacion);
    }

    while (!isAtEnd() && !check(TokenType::CORCHETE_CIERRA)) {
        if (check(TokenType::LLAVE_CIERRA) ||
            check(TokenType::PUNTO_Y_COMA) ||
            check(TokenType::FIN_ARCHIVO)) {
            break;
        }

        if (matchLexema("edad")) {
            consumir(TokenType::DOS_PUNTOS, "Se esperaba ':' despues de edad.");

            if (check(TokenType::ENTERO)) {
                Token t = advance();
                int valor = stoi(t.lexema);

                if (valor <= 0) {
                    errorManager->agregarError(
                        t.lexema,
                        "Edad invalida",
                        "La edad debe ser un entero positivo mayor que 0.",
                        t.linea,
                        t.columna,
                        "ERROR"
                        );
                } else if (valor > 100) {
                    errorManager->agregarError(
                        t.lexema,
                        "Edad fuera de rango",
                        "La edad no puede ser mayor a 100 años.",
                        t.linea,
                        t.columna,
                        "ERROR"
                        );
                } else {
                    edad = valor;
                }
            } else if (check(TokenType::ERROR)) {
                advance();
            } else {
                reportarErrorActual("Error sintactico", "Se esperaba un entero valido en edad.");
                if (!isAtEnd()) advance();
            }
        } else if (matchLexema("tipo_sangre")) {
            consumir(TokenType::DOS_PUNTOS, "Se esperaba ':' despues de tipo_sangre.");

            if (check(TokenType::CADENA) || check(TokenType::TIPO_SANGRE_LITERAL)) {
                string valor = advance().lexema;

                if (esTipoSangreValido(valor)) {
                    tipoSangre = valor;
                } else {
                    errorManager->agregarError(
                        valor,
                        "Tipo de sangre invalido",
                        "Valores válidos: O+, O-, A+, A-, B+, B-, AB+, AB-.",
                        previous().linea,
                        previous().columna,
                        "ERROR"
                        );
                }
            } else if (check(TokenType::ERROR)) {
                advance();
            } else {
                reportarErrorActual("Error sintactico", "Se esperaba un tipo de sangre valido en tipo_sangre.");
                if (!isAtEnd()) advance();
            }
        } else if (matchLexema("habitacion")) {
            consumir(TokenType::DOS_PUNTOS, "Se esperaba ':' despues de habitacion.");

            if (check(TokenType::ENTERO)) {
                Token t = advance();
                int valor = stoi(t.lexema);

                if (valor <= 0) {
                    errorManager->agregarError(
                        t.lexema,
                        "Habitacion invalida",
                        "La habitacion debe ser un entero positivo mayor que 0.",
                        t.linea,
                        t.columna,
                        "ERROR"
                        );
                } else {
                    habitacion = valor;
                }
            } else if (check(TokenType::ERROR)) {
                advance();
            } else {
                reportarErrorActual("Error sintactico", "Se esperaba un entero valido en habitacion.");
                if (!isAtEnd()) advance();
            }
        } else {
            reportarErrorActual("Error sintactico", "Atributo invalido en paciente.");
            sincronizarHastaCierreDeAtributos(tokens, pos);

            if (check(TokenType::LLAVE_CIERRA) ||
                check(TokenType::PUNTO_Y_COMA) ||
                check(TokenType::FIN_ARCHIVO)) {
                break;
            }
        }

        if (check(TokenType::COMA)) {
            advance();
        }
    }

    if (check(TokenType::CORCHETE_CIERRA)) {
        advance();
    } else {
        reportarErrorActual("Error sintactico", "Se esperaba ']' para cerrar los atributos del paciente.");
        sincronizarHastaFinDeRegistro(tokens, pos);
    }

    return Paciente(nombre, edad, tipoSangre, habitacion);
}

Medico ParserBasico::parseMedico() {
    string nombre = "";
    string especialidad = "";
    string codigo = "";

    consumir(TokenType::DOS_PUNTOS, "Se esperaba ':' despues de medico.");

    if (check(TokenType::CADENA)) {
        nombre = advance().lexema;
    } else {
        reportarErrorActual("Error sintactico", "Se esperaba el nombre del medico como cadena.");
        if (!isAtEnd()) advance();
    }

    if (!consumir(TokenType::CORCHETE_ABRE, "Se esperaba '[' en los atributos del medico.")) {
        sincronizarHastaFinDeRegistro(tokens, pos);
        return Medico(nombre, especialidad, codigo);
    }

    while (!isAtEnd() && !check(TokenType::CORCHETE_CIERRA)) {
        if (check(TokenType::LLAVE_CIERRA) ||
            check(TokenType::PUNTO_Y_COMA) ||
            check(TokenType::FIN_ARCHIVO)) {
            break;
        }

        if (matchLexema("especialidad")) {
            consumir(TokenType::DOS_PUNTOS, "Se esperaba ':' despues de especialidad.");

            if (check(TokenType::CADENA) || check(TokenType::ESPECIALIDAD) || check(TokenType::IDENTIFICADOR)) {
                string valor = advance().lexema;

                if (esEspecialidadValida(valor)) {
                    especialidad = valor;
                } else {
                    errorManager->agregarError(
                        valor,
                        "Especialidad invalida",
                        "Valores válidos: CARDIOLOGIA, NEUROLOGIA, PEDIATRIA, CIRUGIA, MEDICINA_GENERAL, ONCOLOGIA.",
                        previous().linea,
                        previous().columna,
                        "ERROR"
                        );
                }
            } else if (check(TokenType::ERROR)) {
                advance();
            } else {
                reportarErrorActual("Error sintactico", "Se esperaba una especialidad valida.");
                if (!isAtEnd()) advance();
            }
        } else if (matchLexema("codigo")) {
            consumir(TokenType::DOS_PUNTOS, "Se esperaba ':' despues de codigo.");

            if (check(TokenType::ID) || check(TokenType::CADENA)) {
                codigo = advance().lexema;
            } else if (check(TokenType::ERROR)) {
                advance();
            } else {
                reportarErrorActual("Error sintactico", "Se esperaba un codigo de medico.");
                if (!isAtEnd()) advance();
            }
        } else {
            reportarErrorActual("Error sintactico", "Atributo invalido en medico.");
            sincronizarHastaCierreDeAtributos(tokens, pos);

            if (check(TokenType::LLAVE_CIERRA) ||
                check(TokenType::PUNTO_Y_COMA) ||
                check(TokenType::FIN_ARCHIVO)) {
                break;
            }
        }

        if (check(TokenType::COMA)) {
            advance();
        }
    }

    if (check(TokenType::CORCHETE_CIERRA)) {
        advance();
    } else {
        reportarErrorActual("Error sintactico", "Se esperaba ']' para cerrar los atributos del medico.");
        sincronizarHastaFinDeRegistro(tokens, pos);
    }

    return Medico(nombre, especialidad, codigo);
}

Cita ParserBasico::parseCita() {
    string nombrePaciente = "";
    string nombreMedico = "";
    string fecha = "";
    string hora = "";

    consumir(TokenType::DOS_PUNTOS, "Se esperaba ':' despues de cita.");

    if (check(TokenType::CADENA)) {
        nombrePaciente = advance().lexema;
    } else {
        reportarErrorActual("Error sintactico", "Se esperaba el nombre del paciente en la cita.");
        if (!isAtEnd()) advance();
    }

    if (check(TokenType::IDENTIFICADOR) && checkLexema("con")) {
        advance();
    } else {
        reportarErrorActual("Error sintactico", "Se esperaba la palabra 'con' en la cita.");
        if (!isAtEnd() && !check(TokenType::CADENA)) {
            advance();
        }
    }

    if (check(TokenType::CADENA)) {
        nombreMedico = advance().lexema;
    } else {
        reportarErrorActual("Error sintactico", "Se esperaba el nombre del medico en la cita.");
        if (!isAtEnd()) advance();
    }

    if (!consumir(TokenType::CORCHETE_ABRE, "Se esperaba '[' en los atributos de la cita.")) {
        sincronizarHastaFinDeRegistro(tokens, pos);
        return Cita(nombrePaciente, nombreMedico, fecha, hora);
    }

    while (!isAtEnd() && !check(TokenType::CORCHETE_CIERRA)) {
        if (check(TokenType::LLAVE_CIERRA) ||
            check(TokenType::PUNTO_Y_COMA) ||
            check(TokenType::FIN_ARCHIVO)) {
            break;
        }

        if (matchLexema("fecha")) {
            consumir(TokenType::DOS_PUNTOS, "Se esperaba ':' despues de fecha.");

            if (check(TokenType::FECHA)) {
                fecha = advance().lexema;
            } else if (check(TokenType::ERROR)) {
                advance();
            } else {
                reportarErrorActual("Error sintactico", "Se esperaba una fecha valida.");
                if (!isAtEnd()) advance();
            }
        } else if (matchLexema("hora")) {
            consumir(TokenType::DOS_PUNTOS, "Se esperaba ':' despues de hora.");

            if (check(TokenType::HORA)) {
                hora = advance().lexema;
            } else if (check(TokenType::ERROR)) {
                advance();
            } else {
                reportarErrorActual("Error sintactico", "Se esperaba una hora valida.");
                if (!isAtEnd()) advance();
            }
        } else {
            reportarErrorActual("Error sintactico", "Atributo invalido en cita.");
            sincronizarHastaCierreDeAtributos(tokens, pos);

            if (check(TokenType::LLAVE_CIERRA) ||
                check(TokenType::PUNTO_Y_COMA) ||
                check(TokenType::FIN_ARCHIVO)) {
                break;
            }
        }

        if (check(TokenType::COMA)) {
            advance();
        }
    }

    if (check(TokenType::CORCHETE_CIERRA)) {
        advance();
    } else {
        reportarErrorActual("Error sintactico", "Se esperaba ']' para cerrar los atributos de la cita.");
        sincronizarHastaFinDeRegistro(tokens, pos);
    }

    return Cita(nombrePaciente, nombreMedico, fecha, hora);
}

Diagnostico ParserBasico::parseDiagnostico() {
    string nombrePaciente = "";
    string condicion = "";
    string medicamento = "";
    string dosis = "";

    consumir(TokenType::DOS_PUNTOS, "Se esperaba ':' despues de diagnostico.");

    if (check(TokenType::CADENA)) {
        nombrePaciente = advance().lexema;
    } else {
        reportarErrorActual("Error sintactico", "Se esperaba el nombre del paciente en diagnostico.");
        if (!isAtEnd()) advance();
    }

    if (!consumir(TokenType::CORCHETE_ABRE, "Se esperaba '[' en los atributos del diagnostico.")) {
        sincronizarHastaFinDeRegistro(tokens, pos);
        return Diagnostico(nombrePaciente, condicion, medicamento, dosis);
    }

    while (!isAtEnd() && !check(TokenType::CORCHETE_CIERRA)) {
        if (check(TokenType::LLAVE_CIERRA) ||
            check(TokenType::PUNTO_Y_COMA) ||
            check(TokenType::FIN_ARCHIVO)) {
            break;
        }

        if (matchLexema("condicion")) {
            consumir(TokenType::DOS_PUNTOS, "Se esperaba ':' despues de condicion.");

            if (check(TokenType::CADENA)) {
                condicion = advance().lexema;
            } else if (check(TokenType::ERROR)) {
                advance();
            } else {
                reportarErrorActual("Error sintactico", "Se esperaba una cadena en condicion.");
                if (!isAtEnd()) advance();
            }
        } else if (matchLexema("medicamento")) {
            consumir(TokenType::DOS_PUNTOS, "Se esperaba ':' despues de medicamento.");

            if (check(TokenType::CADENA)) {
                medicamento = advance().lexema;
            } else if (check(TokenType::ERROR)) {
                advance();
            } else {
                reportarErrorActual("Error sintactico", "Se esperaba una cadena en medicamento.");
                if (!isAtEnd()) advance();
            }
        } else if (matchLexema("dosis")) {
            consumir(TokenType::DOS_PUNTOS, "Se esperaba ':' despues de dosis.");

            if (check(TokenType::DOSIS) || check(TokenType::IDENTIFICADOR) || check(TokenType::CADENA)) {
                string valor = advance().lexema;

                if (esDosisValida(valor)) {
                    dosis = valor;
                } else {
                    errorManager->agregarError(
                        valor,
                        "Dosis invalida",
                        "Valores válidos: DIARIA, CADA_8_HORAS, CADA_12_HORAS, SEMANAL.",
                        previous().linea,
                        previous().columna,
                        "ERROR"
                        );
                }
            } else if (check(TokenType::ERROR)) {
                advance();
            } else {
                reportarErrorActual("Error sintactico", "Se esperaba una dosis valida.");
                if (!isAtEnd()) advance();
            }
        } else {
            reportarErrorActual("Error sintactico", "Atributo invalido en diagnostico.");
            sincronizarHastaCierreDeAtributos(tokens, pos);

            if (check(TokenType::LLAVE_CIERRA) ||
                check(TokenType::PUNTO_Y_COMA) ||
                check(TokenType::FIN_ARCHIVO)) {
                break;
            }
        }

        if (check(TokenType::COMA)) {
            advance();
        }
    }

    if (check(TokenType::CORCHETE_CIERRA)) {
        advance();
    } else {
        reportarErrorActual("Error sintactico", "Se esperaba ']' para cerrar los atributos del diagnostico.");
        sincronizarHastaFinDeRegistro(tokens, pos);
    }

    return Diagnostico(nombrePaciente, condicion, medicamento, dosis);
}