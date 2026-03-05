#include <print>
#include <vector>

#include "lexer.h"
#include "parser.h"
#include "interpret.h"


int main(const int argc, const char** argv) {
    if (argc <= 1) {
        std::println("Buddy give me something to work with here");
        return 1;
    }

    Lexer lexer(argv[1]);
    const std::vector<Token> tokens = lexer.tokenise();

    // Now parse into ast tree
    Parser parser(tokens);
    const auto root = parser.parse();
    const double result = evaluate(root);
    std::println("{}", result);
    return 0;
}
