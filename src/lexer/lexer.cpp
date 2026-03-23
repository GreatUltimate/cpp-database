#include "lexer.h"
#include <cctype>

Lexer::Lexer(const std::string& input) : input(input), pos(0) {}

void Lexer::skip_whitespace() {
    while (pos < input.length() && std::isspace(input[pos])) {
        pos++;
    }
}

Token Lexer::next_token() {
    skip_whitespace();

    if (pos >= input.length()) {
        return {TokenType::EOF_TOKEN, ""};
    }

    if (std::isalpha(input[pos])) {
        std::string text;
        while (pos < input.length() && (std::isalnum(input[pos]) || input[pos] == '_' || input[pos] == '@' || input[pos] == '.')) {
            text += input[pos++];
        }

        if (text == "select" || text == "SELECT") return {TokenType::KEYWORD_SELECT, text};
        if (text == "insert" || text == "INSERT") return {TokenType::KEYWORD_INSERT, text};
        
        return {TokenType::IDENTIFIER, text};
    }

    if (std::isdigit(input[pos])) {
        std::string text;
        while (pos < input.length() && std::isdigit(input[pos])) {
            text += input[pos++];
        }
        return {TokenType::NUMBER, text};
    }

    if (input[pos] == ';') {
        pos++;
        return {TokenType::SEMICOLON, ";"};
    }

    return {TokenType::INVALID, std::string(1, input[pos++])};
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;
    Token token;
    do {
        token = next_token();
        tokens.push_back(token);
    } while (token.type != TokenType::EOF_TOKEN && token.type != TokenType::INVALID);
    return tokens;
}
