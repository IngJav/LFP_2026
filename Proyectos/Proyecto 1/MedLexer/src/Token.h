#ifndef TOKEN_H
#define TOKEN_H

#include <string>
#include <ostream>

enum class TokenType {
    // Secciones principales
    HOSPITAL,
    PACIENTES,
    MEDICOS,
    CITAS,
    DIAGNOSTICOS,

    // Registros
    PACIENTE,
    MEDICO,
    CITA,
    DIAGNOSTICO,

    // Atributos
    EDAD,
    TIPO_SANGRE,
    HABITACION,
    ESPECIALIDAD_CAMPO,
    CODIGO,
    FECHA_CAMPO,
    HORA_CAMPO,
    CONDICION,
    MEDICAMENTO,
    DOSIS_CAMPO,

    // Literales
    CADENA,
    ENTERO,
    FECHA,
    HORA,
    ID,

    // Enumeraciones
    ESPECIALIDAD,
    DOSIS,
    TIPO_SANGRE_LITERAL,

    // Delimitadores
    LLAVE_ABRE,
    LLAVE_CIERRA,
    CORCHETE_ABRE,
    CORCHETE_CIERRA,
    DOS_PUNTOS,
    COMA,
    PUNTO_Y_COMA,

    // Otros
    IDENTIFICADOR,
    FIN_ARCHIVO,
    ERROR


};

std::string tokenTypeToString(TokenType tipo);

class Token {
public:
    std::string lexema;
    TokenType tipo;
    int linea;
    int columna;

    Token(const std::string& lexema, TokenType tipo, int linea, int columna);
};

std::ostream& operator<<(std::ostream& os, TokenType tipo);

#endif