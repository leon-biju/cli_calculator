#include <print>
#include "lexer.h"
#include <vector>

#include "parser.h"

int main(const int argc, const char** argv) {
    if (argc <= 1) {
        std::println("Buddy give me something to work with here");
        return 1;
    }

    Lexer lexer(argv[1]);
    std::vector<Token> tokens = lexer.tokenise();
    std::println("{} tokens", tokens.size());
    for (auto [type, value] : tokens) {
        std::print("{}", to_string(type));

        if (type == TokenType::NUMBER) {
            std::print("{}", value);
        }
        std::print("\n");

    }
    // Now we parse this
    Parser parser(tokens);
    std::unique_ptr<Node> root = parser.expr();

    return 0;
}
