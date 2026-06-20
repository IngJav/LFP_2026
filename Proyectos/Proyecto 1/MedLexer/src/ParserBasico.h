#ifndef PARSERBASICO_H
#define PARSERBASICO_H

#include <vector>
#include <string>
#include "Token.h"
#include "HospitalData.h"
#include "ErrorManager.h"

class ParserBasico {
private:
    std::vector<Token> tokens;
    size_t pos;
    ErrorManager* errorManager;

    bool isAtEnd() const;
    Token peek() const;
    Token previous() const;
    Token advance();

    bool check(TokenType tipo) const;
    bool checkLexema(const std::string& lexema) const;
    bool match(TokenType tipo);
    bool matchLexema(const std::string& lexema);

    bool consumir(TokenType tipo, const std::string& descripcionError);
    bool consumirLexema(const std::string& lexema, const std::string& descripcionError);

    void reportarErrorActual(const std::string& tipo, const std::string& descripcion);

    void parseHospital(HospitalData& data);
    void parseSeccionPacientes(HospitalData& data);
    void parseSeccionMedicos(HospitalData& data);
    void parseSeccionCitas(HospitalData& data);
    void parseSeccionDiagnosticos(HospitalData& data);

    Paciente parsePaciente();
    Medico parseMedico();
    Cita parseCita();
    Diagnostico parseDiagnostico();

public:
    ParserBasico(const std::vector<Token>& tokens, ErrorManager* errorManager);

    HospitalData parsear();
};

#endif