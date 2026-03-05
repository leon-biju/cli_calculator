#include "parser.h"

#include <complex>
#include <utility>

Parser::Parser(const std::vector<Token> &tokens): tokens{tokens}, pos{0} {}

std::unique_ptr<Node> Parser::parse() {
    return expr();
}

Token Parser::peek_token() const {
    return tokens[pos];
}

Token Parser::advance_token() {
    return tokens[pos++];
}

std::unique_ptr<Node> Parser::expr() {
    auto left = term();

    while (peek_token().type == TokenType::PLUS ||
        peek_token().type == TokenType::MINUS) {
        Token op = advance_token();
        auto right = term();

        auto node = std::make_unique<Node>();
        switch (op.type) {
            case TokenType::PLUS:
                node->type = NodeType::ADD;
                break;
            case TokenType::MINUS:
                node->type = NodeType::SUB;
                break;
            default:
                std::unreachable();

        }
        node->left = std::move(left);
        node->right = std::move(right);
        left = std::move(node);
    }

    return left;
}

std::unique_ptr<Node> Parser::term() {
    auto left = factor();

    while (peek_token().type == TokenType::MULTIPLY ||
        peek_token().type == TokenType::DIVIDE) {
        Token op = advance_token();
        auto right = factor();

        auto node = std::make_unique<Node>();
        switch (op.type) {
            case TokenType::MULTIPLY:
                node->type = NodeType::MUL;
                break;
            case TokenType::DIVIDE:
                node->type = NodeType::DIV;
                break;
            default:
                std::unreachable();
        }
        node->left = std::move(left);
        node->right = std::move(right);
        left = std::move(node);
    }

    return left;
}

std::unique_ptr<Node> Parser::factor() {
    Token t = peek_token();

    // Case 1: Plain number
    if (t.type == TokenType::NUMBER) {
        advance_token();
        auto node = std::make_unique<Node>();
        node->type = NodeType::NUMBER;
        node->value = t.value;
        return node;
    }

    // Case 2: parenthesised expression
    if (t.type == TokenType::LPAREN) {
        advance_token();
        auto node = expr();
        if (peek_token().type != TokenType::RPAREN) {
            throw std::runtime_error("Expected ')'");
        }
        advance_token();
        return node;
    }

    // case 3: unary expression
    if (t.type == TokenType::MINUS) {
        advance_token();
        auto node = std::make_unique<Node>();
        node->type = NodeType::NEGATE;
        node->left = factor();
        return node;
    }

    throw std::runtime_error("Unexpected token");
}