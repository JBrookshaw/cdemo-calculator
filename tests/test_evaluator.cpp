#include "calculator/evaluator.h"

#include <cmath>
#include <exception>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

namespace {

bool nearly_equal(double a, double b) {
    return std::fabs(a - b) < 1e-9;
}

void assert_equal(const std::string& expression, double expected) {
    const double actual = calculator::evaluate_expression(expression);
    if (!nearly_equal(actual, expected)) {
        throw std::runtime_error("Expected " + std::to_string(expected) +
                                 " for '" + expression +
                                 "' but got " + std::to_string(actual));
    }
}

template <typename ExceptionT>
void assert_throws(const std::string& expression) {
    bool threw_expected = false;

    try {
        (void)calculator::evaluate_expression(expression);
    } catch (const ExceptionT&) {
        threw_expected = true;
    }

    if (!threw_expected) {
        throw std::runtime_error("Expected exception for expression: '" + expression + "'");
    }
}

} // namespace

int main() {
    int passed = 0;
    int failed = 0;

    const std::vector<std::function<void()>> tests = {
        [] { assert_equal("1+2", 3.0); },
        [] { assert_equal("2*3+4", 10.0); },
        [] { assert_equal("2*(3+4)", 14.0); },
        [] { assert_equal("-3+5", 2.0); },
        [] { assert_equal("3.5*2", 7.0); },
        [] { assert_equal("((1+2)*3)/2", 4.5); },
        [] { assert_equal(" 1 + 2 * ( 3 + 4 ) ", 15.0); },
        [] { assert_throws<calculator::ParseError>(""); },
        [] { assert_throws<calculator::ParseError>("("); },
        [] { assert_throws<calculator::ParseError>("1..2"); },
        [] { assert_throws<calculator::ParseError>("2+"); },
        [] { assert_throws<calculator::ParseError>("2+abc"); },
        [] { assert_throws<calculator::ParseError>("2+)3"); },
        [] { assert_throws<calculator::MathError>("5/0"); },
        [] { assert_throws<calculator::MathError>("5/(3-3)"); },
    };

    for (const auto& test : tests) {
        try {
            test();
            ++passed;
        } catch (const std::exception& ex) {
            ++failed;
            std::cerr << "Test failed: " << ex.what() << '\n';
        }
    }

    std::cout << "Passed: " << passed << ", Failed: " << failed << '\n';
    return failed == 0 ? 0 : 1;
}
