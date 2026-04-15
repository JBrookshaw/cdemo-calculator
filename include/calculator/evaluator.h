#ifndef CALCULATOR_EVALUATOR_H
#define CALCULATOR_EVALUATOR_H

#include <stdexcept>
#include <string>
#include <string_view>

namespace calculator {

class ParseError : public std::runtime_error {
public:
    explicit ParseError(const std::string& message);
};

class MathError : public std::runtime_error {
public:
    explicit MathError(const std::string& message);
};

double evaluate_expression(std::string_view input);

} // namespace calculator

#endif // CALCULATOR_EVALUATOR_H
