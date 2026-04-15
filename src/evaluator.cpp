#include "calculator/evaluator.h"

#include <cctype>
#include <cmath>
#include <string>
#include <utility>

namespace calculator {

ParseError::ParseError(const std::string& message)
    : std::runtime_error(message) {}

MathError::MathError(const std::string& message)
    : std::runtime_error(message) {}

namespace {

class Parser {
public:
    explicit Parser(std::string_view text)
        : input_(text), pos_(0) {}

    double parse() {
        skip_whitespace();
        if (at_end()) {
            throw ParseError("Empty expression");
        }

        const double result = parse_add_sub();

        skip_whitespace();
        if (!at_end()) {
            throw ParseError("Unexpected token '" + std::string(1, current_char()) +
                             "' at position " + std::to_string(pos_));
        }

        return result;
    }

private:
    double parse_add_sub() {
        double lhs = parse_mul_div();

        while (true) {
            skip_whitespace();
            if (match('+')) {
                lhs += parse_mul_div();
            } else if (match('-')) {
                lhs -= parse_mul_div();
            } else {
                break;
            }
        }

        return lhs;
    }

    double parse_mul_div() {
        double lhs = parse_unary();

        while (true) {
            skip_whitespace();
            if (match('*')) {
                lhs *= parse_unary();
            } else if (match('/')) {
                const double rhs = parse_unary();
                if (std::fpclassify(rhs) == FP_ZERO) {
                    throw MathError("Division by zero at position " + std::to_string(pos_));
                }
                lhs /= rhs;
            } else {
                break;
            }
        }

        return lhs;
    }

    double parse_unary() {
        skip_whitespace();

        if (match('+')) {
            return parse_unary();
        }
        if (match('-')) {
            return -parse_unary();
        }

        return parse_primary();
    }

    double parse_primary() {
        skip_whitespace();

        if (match('(')) {
            const double value = parse_add_sub();
            skip_whitespace();
            if (!match(')')) {
                throw ParseError("Missing closing ')' at position " + std::to_string(pos_));
            }
            return value;
        }

        if (at_end()) {
            throw ParseError("Unexpected end of expression at position " + std::to_string(pos_));
        }

        if (std::isdigit(static_cast<unsigned char>(current_char())) || current_char() == '.') {
            return parse_number();
        }

        throw ParseError("Invalid token '" + std::string(1, current_char()) +
                         "' at position " + std::to_string(pos_));
    }

    double parse_number() {
        const std::size_t start = pos_;
        bool seen_digit = false;
        bool seen_dot = false;

        while (!at_end()) {
            const char ch = current_char();
            if (std::isdigit(static_cast<unsigned char>(ch))) {
                seen_digit = true;
                ++pos_;
                continue;
            }

            if (ch == '.') {
                if (seen_dot) {
                    throw ParseError("Malformed number at position " + std::to_string(pos_));
                }
                seen_dot = true;
                ++pos_;
                continue;
            }

            break;
        }

        if (!seen_digit) {
            throw ParseError("Malformed number at position " + std::to_string(start));
        }

        const std::string token(input_.substr(start, pos_ - start));

        try {
            std::size_t parsed = 0;
            const double value = std::stod(token, &parsed);
            if (parsed != token.size()) {
                throw ParseError("Malformed number at position " + std::to_string(start));
            }
            return value;
        } catch (const std::invalid_argument&) {
            throw ParseError("Malformed number at position " + std::to_string(start));
        } catch (const std::out_of_range&) {
            throw ParseError("Number out of range at position " + std::to_string(start));
        }
    }

    void skip_whitespace() {
        while (!at_end() && std::isspace(static_cast<unsigned char>(current_char()))) {
            ++pos_;
        }
    }

    bool match(const char ch) {
        if (!at_end() && current_char() == ch) {
            ++pos_;
            return true;
        }
        return false;
    }

    bool at_end() const {
        return pos_ >= input_.size();
    }

    char current_char() const {
        return input_[pos_];
    }

    std::string_view input_;
    std::size_t pos_;
};

} // namespace

double evaluate_expression(std::string_view input) {
    Parser parser(input);
    return parser.parse();
}

} // namespace calculator
