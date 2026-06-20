#include "Token.h"

Token::Token()
    : number(0), lexeme(""), type(TokenType::UNKNOWN), line(1), column(1) {}

Token::Token(int number, const std::string& lexeme, TokenType type, int line, int column)
    : number(number), lexeme(lexeme), type(type), line(line), column(column) {}

std::string tokenTypeToString(TokenType type) {
    switch (type) {
        case TokenType::TABLERO: return "TABLERO";
        case TokenType::COLUMNA: return "COLUMNA";
        case TokenType::TAREA: return "tarea";
        case TokenType::PRIORIDAD: return "prioridad";
        case TokenType::RESPONSABLE: return "responsable";
        case TokenType::FECHA_LIMITE: return "fecha_limite";
        case TokenType::ALTA: return "ALTA";
        case TokenType::MEDIA: return "MEDIA";
        case TokenType::BAJA: return "BAJA";
        case TokenType::STRING: return "CADENA";
        case TokenType::DATE: return "FECHA";
        case TokenType::INTEGER: return "ENTERO";
        case TokenType::LBRACE: return "LLAVE_ABRE";
        case TokenType::RBRACE: return "LLAVE_CIERRA";
        case TokenType::LBRACKET: return "CORCHETE_ABRE";
        case TokenType::RBRACKET: return "CORCHETE_CIERRA";
        case TokenType::COLON: return "DOS_PUNTOS";
        case TokenType::COMMA: return "COMA";
        case TokenType::SEMICOLON: return "PUNTO_COMA";
        case TokenType::END_OF_FILE: return "EOF";
        case TokenType::UNKNOWN: return "DESCONOCIDO";
        default: return "DESCONOCIDO";
    }
}

bool isPriorityToken(TokenType type) {
    return type == TokenType::ALTA || type == TokenType::MEDIA || type == TokenType::BAJA;
}

bool isAttributeToken(TokenType type) {
    return type == TokenType::PRIORIDAD ||
           type == TokenType::RESPONSABLE ||
           type == TokenType::FECHA_LIMITE;
}
