#include <print>

int main(const int argc, const char** argv) {
    if (argc <= 1) {
        std::println("Buddy give me something to work with here");
        return 1;
    }

    std::println("You entered {}", argv[1]);

    return 0;
}