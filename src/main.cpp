#include "calculator/evaluator.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>

namespace {

std::string trim_copy(std::string value) {
    auto not_space = [](unsigned char ch) { return !std::isspace(ch); };

    value.erase(value.begin(),
                std::find_if(value.begin(), value.end(), not_space));
    value.erase(std::find_if(value.rbegin(), value.rend(), not_space).base(),
                value.end());

    return value;
}

std::string join_arguments(int argc, char* argv[]) {
    std::string expression;
    for (int i = 1; i < argc; ++i) {
        if (i > 1) {
            expression += ' ';
        }
        expression += argv[i];
    }
    return expression;
}

int evaluate_and_print(const std::string& expression) {
    try {
        const double result = calculator::evaluate_expression(expression);
        std::cout << result << '\n';
        return 0;
    } catch (const calculator::ParseError& ex) {
        std::cerr << "Error: " << ex.what() << '\n';
        return 1;
    } catch (const calculator::MathError& ex) {
        std::cerr << "Error: " << ex.what() << '\n';
        return 1;
    }
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc > 1) {
        return evaluate_and_print(join_arguments(argc, argv));
    }

    std::string line;
    while (true) {
        std::cout << "> " << std::flush;
        if (!std::getline(std::cin, line)) {
            std::cout << '\n';
            break;
        }

        const std::string trimmed = trim_copy(line);
        if (trimmed.empty()) {
            continue;
        }
        if (trimmed == "exit" || trimmed == "quit") {
            break;
        }

        evaluate_and_print(trimmed);
    }

    return 0;
}
