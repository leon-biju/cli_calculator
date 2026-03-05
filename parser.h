//
// Created by leon on 3/5/26.
//

#ifndef CLI_CALCULATOR_PARSER_H
#define CLI_CALCULATOR_PARSER_H
#include <memory>
#include <vector>

#include "lexer.h"

enum class NodeType {
    NUMBER,
    ADD, SUB, MUL, DIV,
    NEGATE
};

struct Node {
    NodeType type;
    double value;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;
};

class Parser {
public:
    explicit Parser(const std::vector<Token>& tokens);
    std::unique_ptr<Node> parse();

private:
    std::vector<Token> tokens;
    std::size_t pos;

    std::unique_ptr<Node> expr();
    std::unique_ptr<Node> term();
    std::unique_ptr<Node> factor();

    Token peek_token() const;
    Token advance_token();
};

#endif //CLI_CALCULATOR_PARSER_H