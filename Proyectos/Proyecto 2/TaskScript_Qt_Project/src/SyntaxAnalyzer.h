#ifndef SYNTAX_ANALYZER_H
#define SYNTAX_ANALYZER_H

#include "Token.h"
#include "TaskModel.h"
#include "DerivationNode.h"
#include "ErrorManager.h"

#include <memory>
#include <string>
#include <vector>

struct ParseResult {
    Board board;
    std::shared_ptr<DerivationNode> root;
    bool success;
};

class SyntaxAnalyzer {
private:
    // TOKENS Y CONTROL DEL PARSER
    std::vector<Token> tokens;
    size_t current;
    ErrorManager& errorManager;
    // MODELO DEL TABLERO
    Board board;
    // ÁRBOL DE DERIVACIÓN
    std::shared_ptr<DerivationNode> root;
    int nodeCounter;

    std::shared_ptr<DerivationNode> createNode(const std::string& label, bool terminal);
    void addTerminal(std::shared_ptr<DerivationNode> parent, const Token& token);
    void addErrorNode(std::shared_ptr<DerivationNode> parent, const std::string& label);
    // NAVEGACIÓN DE TOKENS
    const Token& peek() const;
    const Token& previous() const;
    bool isAtEnd() const;
    bool check(TokenType type) const;
    bool match(TokenType type);
    void advance();
    void skipUnknownTokens();

    // VALIDACIÓN Y RECUPERACIÓN
    bool expect(TokenType expected,
                std::shared_ptr<DerivationNode> parent,
                const std::string& readableExpected);

    bool isSynchronizationToken(TokenType type) const;

    // Decide si se debe avanzar después de un error.
    // Evita que el parser consuma tokens importantes como COLUMNA o tarea.
    bool shouldAdvanceAfterMismatch(TokenType expected, TokenType found) const;

    // Define gravedad según el token esperado.
    std::string severityForExpected(TokenType expected) const;

    // PRODUCCIONES DE LA GRAMÁTICA
    void parseProgram();
    BoardColumn parseColumn(std::shared_ptr<DerivationNode> parent);
    TaskItem parseTask(std::shared_ptr<DerivationNode> parent);
    void parseAttributes(TaskItem& task, std::shared_ptr<DerivationNode> parent);
    void parseAttribute(TaskItem& task, std::shared_ptr<DerivationNode> parent);

    // AUXILIARES
    std::string cleanString(const std::string& lexeme) const;
    std::string tokenDescription(const Token& token) const;

    bool isValidDateValue(const std::string& date) const;
    bool isLeapYear(int year) const;

    bool isValidTextValue(const std::string& text) const;

    // GRAPHVIZ
    void buildDotRecursive(const std::shared_ptr<DerivationNode>& node, std::string& dot) const;
    std::string escapeDot(const std::string& text) const;

public:
    SyntaxAnalyzer(const std::vector<Token>& tokens, ErrorManager& errorManager);

    ParseResult parse();
    std::string graphvizDot() const;
};

#endif