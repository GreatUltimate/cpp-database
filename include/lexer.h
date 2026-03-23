#ifndef LEXER_H
#define LEXER_H

#include <string>
#include <vector>

enum class TokenType {
    KEYWORD_SELECT,
    KEYWORD_INSERT,
    IDENTIFIER,
    NUMBER,
    SEMICOLON,
    EOF_TOKEN,
    INVALID
};

struct Token {
    TokenType type;
    std::string text;
};

class Lexer {
public:
    explicit Lexer(const std::string& input);
    std::vector<Token> tokenize();

private:
    std::string input;
    size_t pos;

    Token next_token();
    void skip_whitespace();
};

#endif // LEXER_H
