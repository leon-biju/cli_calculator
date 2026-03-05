//
// Created by leon on 3/5/26.
//

#ifndef CLI_CALCULATOR_INTERPRET_H
#define CLI_CALCULATOR_INTERPRET_H
#include <memory>
#include "parser.h"

inline double evaluate(const std::unique_ptr<Node>& node) {
    switch (node->type) {
        case NodeType::NUMBER: return node->value;
        case NodeType::ADD: return evaluate(node->left) + evaluate(node->right);
        case NodeType::SUB: return evaluate(node->left) - evaluate(node->right);
        case NodeType::MUL: return evaluate(node->left) * evaluate(node->right);
        case NodeType::DIV:
            if (evaluate(node->right) == 0) {
                throw std::runtime_error("Division by zero");
            }
            return evaluate(node->left) / evaluate(node->right);
        case NodeType::NEGATE: return -evaluate(node->left);
    }
}

#endif //CLI_CALCULATOR_INTERPRET_H