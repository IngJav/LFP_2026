#include "SyntaxAnalyzer.h"

#include <cctype>
#include <sstream>

// CONSTANTES INTERNAS DE RECUPERACIÓN
static const std::string INVALID_DATE_MARKER = "__INVALID_DATE__";
static const std::string INVALID_PRIORITY_MARKER = "__INVALID_PRIORITY__";
static const std::string INVALID_RESPONSIBLE_MARKER = "__INVALID_RESPONSIBLE__";

// CONSTRUCTOR
SyntaxAnalyzer::SyntaxAnalyzer(const std::vector<Token>& tokens, ErrorManager& errorManager)
    : tokens(tokens),
    current(0),
    errorManager(errorManager),
    nodeCounter(0) {
}

// ÁRBOL DE DERIVACIÓN
std::shared_ptr<DerivationNode> SyntaxAnalyzer::createNode(const std::string& label, bool terminal) {
    return std::make_shared<DerivationNode>(nodeCounter++, label, terminal);
}

void SyntaxAnalyzer::addTerminal(std::shared_ptr<DerivationNode> parent, const Token& token) {
    if (!parent) return;

    std::string label = token.lexeme;

    if (token.type == TokenType::END_OF_FILE) {
        label = "EOF";
    }

    parent->children.push_back(createNode(label, true));
}

void SyntaxAnalyzer::addErrorNode(std::shared_ptr<DerivationNode> parent, const std::string& label) {
    if (!parent) return;

    parent->children.push_back(createNode("ERROR: " + label, true));
}

// NAVEGACIÓN DE TOKENS
const Token& SyntaxAnalyzer::peek() const {
    if (current < tokens.size()) {
        return tokens[current];
    }

    static Token eof(0, "EOF", TokenType::END_OF_FILE, 1, 1);
    return eof;
}

const Token& SyntaxAnalyzer::previous() const {
    if (current == 0 || tokens.empty()) {
        return peek();
    }

    return tokens[current - 1];
}

bool SyntaxAnalyzer::isAtEnd() const {
    return peek().type == TokenType::END_OF_FILE;
}

bool SyntaxAnalyzer::check(TokenType type) const {
    return peek().type == type;
}

void SyntaxAnalyzer::advance() {
    if (!isAtEnd()) {
        current++;
    }
}

bool SyntaxAnalyzer::match(TokenType type) {
    skipUnknownTokens();

    if (check(type)) {
        advance();
        return true;
    }

    return false;
}

void SyntaxAnalyzer::skipUnknownTokens() {
    while (check(TokenType::UNKNOWN)) {
        advance();
    }
}

// VALIDACIÓN Y RECUPERACIÓN DE ERRORES
std::string SyntaxAnalyzer::tokenDescription(const Token& token) const {
    if (token.type == TokenType::END_OF_FILE) {
        return "fin de archivo";
    }

    return "'" + token.lexeme + "'";
}

bool SyntaxAnalyzer::isSynchronizationToken(TokenType type) const {
    return type == TokenType::RBRACE ||
           type == TokenType::RBRACKET ||
           type == TokenType::SEMICOLON ||
           type == TokenType::COMMA ||
           type == TokenType::END_OF_FILE;
}

bool SyntaxAnalyzer::shouldAdvanceAfterMismatch(TokenType expected, TokenType found) const {
    // Nunca avanzar sobre EOF.
    if (found == TokenType::END_OF_FILE) {
        return false;
    }

    // No avanzar sobre tokens de sincronización.
    if (isSynchronizationToken(found)) {
        return false;
    }

    // Si falta llave de apertura y ya viene una producción válida,
    // no se debe consumir esa producción.
    if (expected == TokenType::LBRACE &&
        (found == TokenType::COLUMNA || found == TokenType::TAREA)) {
        return false;
    }

    // Si falta dos puntos y ya viene el valor,
    // se deja el valor para que pueda continuar el análisis.
    if (expected == TokenType::COLON &&
        (found == TokenType::STRING ||
         found == TokenType::DATE ||
         isPriorityToken(found))) {
        return false;
    }

    // Si falta una cadena y aparece un token estructural,
    // no se debe consumir el token estructural.
    if (expected == TokenType::STRING &&
        (found == TokenType::LBRACE ||
         found == TokenType::LBRACKET ||
         found == TokenType::RBRACE ||
         found == TokenType::RBRACKET ||
         found == TokenType::COLUMNA ||
         found == TokenType::TAREA)) {
        return false;
    }

    // Si falta fecha y aparece coma o cierre de corchete,
    // se deja para continuar la lista de atributos.
    if (expected == TokenType::DATE &&
        (found == TokenType::COMMA ||
         found == TokenType::RBRACKET)) {
        return false;
    }

    return true;
}

std::string SyntaxAnalyzer::severityForExpected(TokenType expected) const {
    // Faltas estructurales importantes.
    if (expected == TokenType::LBRACE ||
        expected == TokenType::RBRACE ||
        expected == TokenType::LBRACKET ||
        expected == TokenType::RBRACKET) {
        return "CRITICO";
    }

    return "ERROR";
}

bool SyntaxAnalyzer::expect(TokenType expected,
                            std::shared_ptr<DerivationNode> parent,
                            const std::string& readableExpected) {
    skipUnknownTokens();

    if (check(expected)) {
        addTerminal(parent, peek());
        advance();
        return true;
    }

    const Token& token = peek();

    errorManager.addSyntaxError(
        token.lexeme,
        "Se esperaba " + readableExpected + ", se encontró " + tokenDescription(token) + ".",
        token.line,
        token.column,
        severityForExpected(expected)
        );

    addErrorNode(parent, "se esperaba " + readableExpected);

    if (shouldAdvanceAfterMismatch(expected, token.type)) {
        advance();
    }

    return false;
}

// EJECUCIÓN PRINCIPAL
ParseResult SyntaxAnalyzer::parse() {
    board = Board();
    root = createNode("<programa>", false);

    parseProgram();

    ParseResult result;
    result.board = board;
    result.root = root;
    result.success = !errorManager.hasErrors();

    return result;
}

// <programa> ::= TABLERO CADENA "{" <columnas> "}" ";"
void SyntaxAnalyzer::parseProgram() {
    expect(TokenType::TABLERO, root, "'TABLERO'");

    if (check(TokenType::STRING)) {
        board.name = cleanString(peek().lexeme);
    }

    expect(TokenType::STRING, root, "una cadena con el nombre del tablero");
    expect(TokenType::LBRACE, root, "'{'");

    auto columnasNode = createNode("<columnas>", false);
    root->children.push_back(columnasNode);

    bool foundColumn = false;

    while (!isAtEnd() && !check(TokenType::RBRACE)) {
        skipUnknownTokens();

        if (check(TokenType::COLUMNA)) {
            foundColumn = true;

            BoardColumn column = parseColumn(columnasNode);

            // Solo se agrega al modelo si la columna tuvo nombre válido.
            if (!column.name.empty()) {
                board.columns.push_back(column);
            }
        } else if (!check(TokenType::RBRACE) && !isAtEnd()) {
            const Token& token = peek();

            errorManager.addSyntaxError(
                token.lexeme,
                "Se esperaba una sección 'COLUMNA' o cierre '}' dentro del tablero.",
                token.line,
                token.column
                );

            addErrorNode(columnasNode, "se esperaba <columna>");
            advance();
        }
    }

    if (!foundColumn) {
        const Token& token = peek();

        errorManager.addSyntaxError(
            token.lexeme,
            "El tablero debe contener al menos una columna.",
            token.line,
            token.column
            );
    }

    expect(TokenType::RBRACE, root, "'}'");
    expect(TokenType::SEMICOLON, root, "';'");

    while (!isAtEnd()) {
        const Token& token = peek();

        errorManager.addSyntaxError(
            token.lexeme,
            "Contenido adicional después del cierre del programa.",
            token.line,
            token.column
            );

        advance();
    }
}

// <columna> ::= COLUMNA CADENA "{" <tareas> "}" ";"
BoardColumn SyntaxAnalyzer::parseColumn(std::shared_ptr<DerivationNode> parent) {
    BoardColumn column;

    auto columnNode = createNode("<columna>", false);
    parent->children.push_back(columnNode);

    // La columna acepta cualquier nombre, pero debe ser CADENA.
    // Ejemplo válido:
    // COLUMNA "En Análisis" { ... };
    // Ejemplo inválido:
    // COLUMNA 123 { ... };

    expect(TokenType::COLUMNA, columnNode, "'COLUMNA'");

    if (check(TokenType::STRING)) {
        const Token& nameToken = peek();
        std::string cleanName = cleanString(nameToken.lexeme);

        if (isValidTextValue(cleanName)) {
            column.name = cleanName;
            addTerminal(columnNode, nameToken);
        } else {
            addErrorNode(columnNode, "nombre de columna inválido");

            errorManager.addSyntaxError(
                nameToken.lexeme,
                "El nombre de la columna contiene caracteres no permitidos y no será utilizado.",
                nameToken.line,
                nameToken.column
                );
        }

        advance();
    } else {
        expect(TokenType::STRING, columnNode, "una cadena con el nombre de la columna");
    }

    expect(TokenType::LBRACE, columnNode, "'{'");

    auto tareasNode = createNode("<tareas>", false);
    columnNode->children.push_back(tareasNode);

    bool foundTask = false;

    while (!isAtEnd() && !check(TokenType::RBRACE)) {
        skipUnknownTokens();

        if (check(TokenType::TAREA)) {
            foundTask = true;

            TaskItem task = parseTask(tareasNode);

            // Si la tarea no tiene nombre, no se agrega al modelo.
            // Esto evita que tareas inválidas aparezcan en reportes.
            if (!task.name.empty()) {
                column.tasks.push_back(task);
            }

            if (check(TokenType::COMMA)) {
                addTerminal(tareasNode, peek());
                advance();
            } else if (check(TokenType::TAREA)) {
                const Token& token = peek();

                errorManager.addSyntaxError(
                    token.lexeme,
                    "Se esperaba ',' entre tareas.",
                    token.line,
                    token.column
                    );
            }
        } else if (!check(TokenType::RBRACE) && !isAtEnd()) {
            const Token& token = peek();

            errorManager.addSyntaxError(
                token.lexeme,
                "Se esperaba una tarea o cierre '}' dentro de la columna.",
                token.line,
                token.column
                );

            addErrorNode(tareasNode, "se esperaba <tarea>");
            advance();
        }
    }

    // Regla actual del proyecto:
    // Cada columna debe contener al menos una tarea.
    // Si en evaluación permiten columnas vacías, este bloque se comenta o elimina.
    if (!foundTask) {
        const Token& token = peek();

        errorManager.addSyntaxError(
            token.lexeme,
            "La columna debe contener al menos una tarea.",
            token.line,
            token.column
            );
    }

    expect(TokenType::RBRACE, columnNode, "'}'");
    expect(TokenType::SEMICOLON, columnNode, "';'");

    return column;
}

// <tarea> ::= tarea ":" CADENA "[" <atributos> "]"
TaskItem SyntaxAnalyzer::parseTask(std::shared_ptr<DerivationNode> parent) {
    TaskItem task;

    auto taskNode = createNode("<tarea>", false);
    parent->children.push_back(taskNode);

    expect(TokenType::TAREA, taskNode, "'tarea'");
    expect(TokenType::COLON, taskNode, "':' después de 'tarea'");

    if (check(TokenType::STRING)) {
        const Token& nameToken = peek();
        std::string cleanName = cleanString(nameToken.lexeme);

        if (isValidTextValue(cleanName)) {
            task.name = cleanName;
            addTerminal(taskNode, nameToken);
        } else {
            addErrorNode(taskNode, "nombre de tarea inválido");

            errorManager.addSyntaxError(
                nameToken.lexeme,
                "El nombre de la tarea contiene caracteres no permitidos y no será utilizado.",
                nameToken.line,
                nameToken.column
                );
        }

        advance();
    } else {
        expect(TokenType::STRING, taskNode, "una cadena con el nombre de la tarea");
    }
    expect(TokenType::LBRACKET, taskNode, "'['");

    auto attributesNode = createNode("<atributos>", false);
    taskNode->children.push_back(attributesNode);

    parseAttributes(task, attributesNode);

    expect(TokenType::RBRACKET, taskNode, "']'");

    const Token& position = previous();

    // VALIDACIÓN DE ATRIBUTOS OBLIGATORIOS
    bool invalidPriority = task.priority == INVALID_PRIORITY_MARKER;
    bool invalidDate = task.dueDate == INVALID_DATE_MARKER;

    // Si la prioridad estaba presente pero era inválida,
    // no se agrega error de "faltante"; solo se limpia para reportes.
    if (invalidPriority) {
        task.priority.clear();
    } else if (task.priority.empty()) {
        errorManager.addSyntaxError(
            task.name,
            "La tarea no tiene atributo obligatorio 'prioridad'.",
            position.line,
            position.column
            );
    }

    bool invalidResponsible = task.responsible == INVALID_RESPONSIBLE_MARKER;

    if (invalidResponsible) {
        task.responsible.clear();
    } else if (task.responsible.empty()) {
        errorManager.addSyntaxError(
            task.name,
            "La tarea no tiene atributo obligatorio 'responsable'.",
            position.line,
            position.column
            );
    }

    // Si fecha_limite estaba presente pero era inválida,
    // no se agrega error de "faltante"; solo se limpia para que no aparezca en Kanban.
    if (invalidDate) {
        task.dueDate.clear();
    } else if (task.dueDate.empty()) {
        errorManager.addSyntaxError(
            task.name,
            "La tarea no tiene atributo obligatorio 'fecha_limite'.",
            position.line,
            position.column
            );
    }

    return task;
}

// <atributos> ::= <atributo> "," <atributos> | <atributo>
void SyntaxAnalyzer::parseAttributes(TaskItem& task, std::shared_ptr<DerivationNode> parent) {
    bool foundAttribute = false;

    while (!isAtEnd() && !check(TokenType::RBRACKET)) {
        skipUnknownTokens();

        if (isAttributeToken(peek().type)) {
            foundAttribute = true;

            parseAttribute(task, parent);

            if (check(TokenType::COMMA)) {
                addTerminal(parent, peek());
                advance();
            } else if (isAttributeToken(peek().type)) {
                const Token& token = peek();

                errorManager.addSyntaxError(
                    token.lexeme,
                    "Se esperaba ',' entre atributos.",
                    token.line,
                    token.column
                    );
            }
        } else if (!check(TokenType::RBRACKET) && !isAtEnd()) {
            const Token& token = peek();

            errorManager.addSyntaxError(
                token.lexeme,
                "Se esperaba un atributo: prioridad, responsable o fecha_limite.",
                token.line,
                token.column
                );

            addErrorNode(parent, "se esperaba <atributo>");
            advance();
        }
    }

    if (!foundAttribute) {
        const Token& token = peek();

        errorManager.addSyntaxError(
            token.lexeme,
            "La tarea debe contener al menos un atributo.",
            token.line,
            token.column
            );
    }
}

// <atributo> ::= prioridad ":" <prioridad>
//              | responsable ":" CADENA
//              | fecha_limite ":" FECHA
void SyntaxAnalyzer::parseAttribute(TaskItem& task, std::shared_ptr<DerivationNode> parent) {
    auto attrNode = createNode("<atributo>", false);
    parent->children.push_back(attrNode);

    // prioridad: ALTA | MEDIA | BAJA
    if (check(TokenType::PRIORIDAD)) {
        expect(TokenType::PRIORIDAD, attrNode, "'prioridad'");
        expect(TokenType::COLON, attrNode, "':' después de 'prioridad'");

        if (isPriorityToken(peek().type)) {
            task.priority = peek().lexeme;
            addTerminal(attrNode, peek());
            advance();
        } else {
            const Token& token = peek();

            task.priority = INVALID_PRIORITY_MARKER;

            errorManager.addSyntaxError(
                token.lexeme,
                "Se esperaba una prioridad válida: ALTA, MEDIA o BAJA.",
                token.line,
                token.column
                );

            addErrorNode(attrNode, "prioridad inválida");

            if (!isSynchronizationToken(token.type)) {
                advance();
            }
        }

        return;
    }

    // responsable: CADENA
    if (check(TokenType::RESPONSABLE)) {
        expect(TokenType::RESPONSABLE, attrNode, "'responsable'");
        expect(TokenType::COLON, attrNode, "':' después de 'responsable'");

        if (check(TokenType::STRING)) {
            const Token& responsibleToken = peek();
            std::string cleanResponsible = cleanString(responsibleToken.lexeme);

            if (isValidTextValue(cleanResponsible)) {
                task.responsible = cleanResponsible;
                addTerminal(attrNode, responsibleToken);
            } else {
                task.responsible = INVALID_RESPONSIBLE_MARKER;
                addErrorNode(attrNode, "responsable inválido");

                errorManager.addSyntaxError(
                    responsibleToken.lexeme,
                    "El responsable contiene caracteres no permitidos y no será utilizado.",
                    responsibleToken.line,
                    responsibleToken.column
                    );
            }

            advance();
            return;
        }

        expect(TokenType::STRING, attrNode, "una cadena con el responsable");
        return;
    }

    // fecha_limite: FECHA
    if (check(TokenType::FECHA_LIMITE)) {
        expect(TokenType::FECHA_LIMITE, attrNode, "'fecha_limite'");
        expect(TokenType::COLON, attrNode, "':' después de 'fecha_limite'");

        if (check(TokenType::DATE)) {
            const Token& dateToken = peek();

            if (isValidDateValue(dateToken.lexeme)) {
                // Fecha válida:
                // Se guarda en la tarea y se agrega al árbol DOT.
                task.dueDate = dateToken.lexeme;
                addTerminal(attrNode, dateToken);
            } else {
                // Fecha inválida:
                // No se guarda en la tarea.
                // No se agrega como terminal válido al árbol DOT.
                // Solo se deja un nodo de error visual.
                task.dueDate = INVALID_DATE_MARKER;
                addErrorNode(attrNode, "fecha inválida");
            }

            advance();
            return;
        }

        expect(TokenType::DATE, attrNode, "una fecha con formato AAAA-MM-DD");
        return;
    }
}

// VALIDACIÓN DE FECHA
bool SyntaxAnalyzer::isLeapYear(int year) const {
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

bool SyntaxAnalyzer::isValidDateValue(const std::string& date) const {
    if (date.size() != 10) {
        return false;
    }

    if (date[4] != '-' || date[7] != '-') {
        return false;
    }

    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            continue;
        }

        if (!std::isdigit(static_cast<unsigned char>(date[i]))) {
            return false;
        }
    }

    int year = std::stoi(date.substr(0, 4));
    int month = std::stoi(date.substr(5, 2));
    int day = std::stoi(date.substr(8, 2));

    if (year < 1) return false;
    if (month < 1 || month > 12) return false;
    if (day < 1) return false;

    int daysByMonth[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if (month == 2 && isLeapYear(year)) {
        return day <= 29;
    }

    return day <= daysByMonth[month - 1];
}

// AUXILIARES
bool SyntaxAnalyzer::isValidTextValue(const std::string& text) const {
    for (char c : text) {
        unsigned char uc = static_cast<unsigned char>(c);

        if (std::isalnum(uc) || c == '_' || c == ' ' || c == '\t' || c == '-') {
            continue;
        }

        if (uc >= 128) {
            continue;
        }

        return false;
    }

    return true;
}

std::string SyntaxAnalyzer::cleanString(const std::string& lexeme) const {
    if (lexeme.empty()) {
        return lexeme;
    }

    // Cadena correcta: "Texto"
    if (lexeme.size() >= 2 && lexeme.front() == '"' && lexeme.back() == '"') {
        return lexeme.substr(1, lexeme.size() - 2);
    }

    // Cadena de recuperación: "Texto
    // Se quita solo la comilla inicial.
    if (lexeme.front() == '"') {
        return lexeme.substr(1);
    }

    return lexeme;
}

std::string SyntaxAnalyzer::escapeDot(const std::string& text) const {
    std::string result;

    for (char c : text) {
        if (c == '"') {
            result += "\\\"";
        } else if (c == '\\') {
            result += "\\\\";
        } else if (c == '\n') {
            result += "\\n";
        } else {
            result += c;
        }
    }

    return result;
}

// GRAPHVIZ DOT
void SyntaxAnalyzer::buildDotRecursive(const std::shared_ptr<DerivationNode>& node, std::string& dot) const {
    if (!node) return;

    std::string fill = node->terminal ? "#D6EAF8" : "#2E75B6";
    std::string font = node->terminal ? "black" : "white";

    dot += "  n" + std::to_string(node->id) +
           " [label=\"" + escapeDot(node->label) +
           "\", fillcolor=\"" + fill +
           "\", fontcolor=\"" + font + "\"];\n";

    for (const auto& child : node->children) {
        buildDotRecursive(child, dot);

        dot += "  n" + std::to_string(node->id) +
               " -> n" + std::to_string(child->id) + ";\n";
    }
}

std::string SyntaxAnalyzer::graphvizDot() const {
    std::string dot;

    dot += "digraph ArbolDerivacion {\n";
    dot += "  rankdir=TB;\n";
    dot += "  node [shape=box, style=filled, fontname=\"Arial\"];\n";

    buildDotRecursive(root, dot);

    dot += "}\n";

    return dot;
}