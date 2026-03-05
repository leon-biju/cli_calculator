//
// Created by leon on 3/4/26.
// This should tokenise the argument into a vector of tokens
#include <stdexcept>
#include <vector>
#include <string_view>


#include "lexer.h"

#include <charconv>


Lexer::Lexer(const std::string_view input): input{input}, pos{0} {}

std::vector<Token> Lexer::tokenise() {
    std::vector<Token> tokens;
    while (pos < input.length()) {
        skip_whitespace();
        const char c = input[pos];
        if (isdigit(c) || c =='.') {
            tokens.push_back(read_number());
            continue;
        }

        switch (c) {
            case ' ':
                break;
            case '(':
                tokens.push_back(Token{TokenType::LPAREN});
                break;
            case ')':
                tokens.push_back(Token{TokenType::RPAREN});
                break;
            case '+':
                tokens.push_back(Token{TokenType::PLUS});
                break;
            case '-':
                tokens.push_back(Token{TokenType::MINUS});
                break;
            case '*':
                tokens.push_back(Token{TokenType::MULTIPLY});
                break;
            case '/':
                tokens.push_back(Token{TokenType::DIVIDE});
                break;
            default:
                throw std::runtime_error("unexpected character");
        }
        pos++;
    }
    tokens.push_back(Token{TokenType::END});
    return tokens;
}

void Lexer::skip_whitespace() {
    while (pos < input.length() && input[pos] == ' ') {
        pos++;
    }
}

Token Lexer::read_number() {
    const int start = pos;
    while (pos < input.length() && (isdigit(input[pos]) || input[pos] == '.')) {
        pos++;
    }
    const auto double_str = input.substr(start, pos - start);
    double value;
    const auto parse_result = std::from_chars(double_str.data(), double_str.data() + double_str.size(), value);

    if (parse_result.ec != std::errc()) {
        throw std::runtime_error(std::string{"invalid number: "} + std::to_string(value));;
    }

    return Token{TokenType::NUMBER, value};
}