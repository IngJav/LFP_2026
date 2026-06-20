#ifndef TOKEN_H
#define TOKEN_H

#include <string>

enum class TokenType {
    TABLERO,
    COLUMNA,
    TAREA,
    PRIORIDAD,
    RESPONSABLE,
    FECHA_LIMITE,
    ALTA,
    MEDIA,
    BAJA,
    STRING,
    DATE,
    INTEGER,
    LBRACE, //{
    RBRACE, //}
    LBRACKET, //[
    RBRACKET, //]
    COLON, //:
    COMMA, //,
    SEMICOLON, //;
    END_OF_FILE, //#
    UNKNOWN
};

struct Token {
    int number;
    std::string lexeme;
    TokenType type;
    int line;
    int column;

    Token();
    Token(int number, const std::string& lexeme, TokenType type, int line, int column);
};

std::string tokenTypeToString(TokenType type);
bool isPriorityToken(TokenType type);
bool isAttributeToken(TokenType type);

#endif
