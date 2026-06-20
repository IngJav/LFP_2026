#include "Token.h"

Token::Token(const std::string& lexema, TokenType tipo, int linea, int columna)
    : lexema(lexema), tipo(tipo), linea(linea), columna(columna) {
}

std::string tokenTypeToString(TokenType tipo) {
    switch (tipo) {
        case TokenType::HOSPITAL: return "HOSPITAL";
        case TokenType::PACIENTES: return "PACIENTES";
        case TokenType::MEDICOS: return "MEDICOS";
        case TokenType::CITAS: return "CITAS";
        case TokenType::DIAGNOSTICOS: return "DIAGNOSTICOS";

        case TokenType::PACIENTE: return "PACIENTE";
        case TokenType::MEDICO: return "MEDICO";
        case TokenType::CITA: return "CITA";
        case TokenType::DIAGNOSTICO: return "DIAGNOSTICO";

        case TokenType::EDAD: return "EDAD";
        case TokenType::TIPO_SANGRE: return "TIPO_SANGRE";
        case TokenType::HABITACION: return "HABITACION";
        case TokenType::ESPECIALIDAD_CAMPO: return "ESPECIALIDAD_CAMPO";
        case TokenType::CODIGO: return "CODIGO";
        case TokenType::FECHA_CAMPO: return "FECHA_CAMPO";
        case TokenType::HORA_CAMPO: return "HORA_CAMPO";
        case TokenType::CONDICION: return "CONDICION";
        case TokenType::MEDICAMENTO: return "MEDICAMENTO";
        case TokenType::DOSIS_CAMPO: return "DOSIS_CAMPO";

        case TokenType::CADENA: return "CADENA";
        case TokenType::ENTERO: return "ENTERO";
        case TokenType::FECHA: return "FECHA";
        case TokenType::HORA: return "HORA";
        case TokenType::ID: return "ID";

        case TokenType::ESPECIALIDAD: return "ESPECIALIDAD";
        case TokenType::DOSIS: return "DOSIS";
        case TokenType::TIPO_SANGRE_LITERAL: return "TIPO_SANGRE_LITERAL";

        case TokenType::LLAVE_ABRE: return "LLAVE_ABRE";
        case TokenType::LLAVE_CIERRA: return "LLAVE_CIERRA";
        case TokenType::CORCHETE_ABRE: return "CORCHETE_ABRE";
        case TokenType::CORCHETE_CIERRA: return "CORCHETE_CIERRA";
        case TokenType::DOS_PUNTOS: return "DOS_PUNTOS";
        case TokenType::COMA: return "COMA";
        case TokenType::PUNTO_Y_COMA: return "PUNTO_Y_COMA";

        case TokenType::IDENTIFICADOR: return "IDENTIFICADOR";
        case TokenType::FIN_ARCHIVO: return "FIN_ARCHIVO";
        case TokenType::ERROR: return "ERROR";
        default: return "DESCONOCIDO";
    }
}

std::ostream& operator<<(std::ostream& os, TokenType tipo) {
    os << tokenTypeToString(tipo);
    return os;
}