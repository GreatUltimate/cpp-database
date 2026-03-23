#include "parser.h"

Parser::Parser(const std::vector<Token>& tokens) : tokens(tokens), pos(0) {}

Token Parser::current_token() {
    if (pos >= tokens.size()) {
        return {TokenType::EOF_TOKEN, ""};
    }
    return tokens[pos];
}

void Parser::advance() {
    pos++;
}

Statement Parser::parse() {
    Token token = current_token();
    Statement stmt;
    stmt.type = StatementType::INVALID;

    if (token.type == TokenType::KEYWORD_INSERT) {
        stmt.type = StatementType::INSERT;
        advance();
        // Simple insert: INSERT <id> <name>
        while (current_token().type != TokenType::EOF_TOKEN && current_token().type != TokenType::SEMICOLON) {
            stmt.args.push_back(current_token().text);
            advance();
        }
    } else if (token.type == TokenType::KEYWORD_SELECT) {
        stmt.type = StatementType::SELECT;
        advance();
        // Simple select: SELECT
        while (current_token().type != TokenType::EOF_TOKEN && current_token().type != TokenType::SEMICOLON) {
            stmt.args.push_back(current_token().text);
            advance();
        }
    }

    return stmt;
}
