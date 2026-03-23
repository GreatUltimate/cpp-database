#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include <vector>
#include <string>

enum class StatementType {
    INSERT,
    SELECT,
    INVALID
};

struct Statement {
    StatementType type;
    std::vector<std::string> args;
};

class Parser {
public:
    explicit Parser(const std::vector<Token>& tokens);
    Statement parse();

private:
    std::vector<Token> tokens;
    size_t pos;

    Token current_token();
    void advance();
};

#endif // PARSER_H
