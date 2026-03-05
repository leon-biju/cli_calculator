//
// Created by leon on 3/4/26.
//

#ifndef CLI_CALCULATOR_LEXER_H
#define CLI_CALCULATOR_LEXER_H

#include <vector>
#include <string_view>

enum class TokenType {
    NUMBER,
    PLUS, MINUS, MULTIPLY, DIVIDE,
    LPAREN, RPAREN,
    END
};

struct Token {
    TokenType type;
    double value; // only useful for NUMBER types
};

class Lexer {
public:
    Lexer(const std::string_view input);
    std::vector<Token> tokenise();

private:
    std::string_view input;
    std::size_t pos;
    void skip_whitespace();
    Token read_number();
};

constexpr std::string_view to_string(const TokenType type) {
    switch (type) {
        case TokenType::LPAREN: return "(";
        case TokenType::RPAREN: return ")";
        case TokenType::PLUS: return "+";
        case TokenType::MINUS: return "-";
        case TokenType::MULTIPLY: return "*";
        case TokenType::DIVIDE: return "/";
        case TokenType::NUMBER: return "NUMBER: ";
        case TokenType::END: return "[EOF]";
        default: return "Unknown";
    }
}

#endif //CLI_CALCULATOR_LEXER_H
