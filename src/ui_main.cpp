#include "calculator/evaluator.h"

#include <cctype>
#include <iomanip>
#include <sstream>
#include <string>

#include <curses.h>

namespace {

std::string format_double(double value) {
    std::ostringstream out;
    out << std::setprecision(15) << value;
    std::string text = out.str();

    if (text.find('.') != std::string::npos) {
        while (!text.empty() && text.back() == '0') {
            text.pop_back();
        }
        if (!text.empty() && text.back() == '.') {
            text.pop_back();
        }
    }

    if (text.empty()) {
        text = "0";
    }

    return text;
}

bool is_allowed_char(int ch) {
    if (ch < 0 || ch > 255) {
        return false;
    }

    const char c = static_cast<char>(ch);
    if (std::isdigit(static_cast<unsigned char>(c))) {
        return true;
    }

    switch (c) {
        case '+':
        case '-':
        case '*':
        case '/':
        case '(':
        case ')':
        case '.':
        case ' ':
            return true;
        default:
            return false;
    }
}

void draw_ui(const std::string& expression,
             const std::string& result,
             const std::string& error) {
    clear();
    mvprintw(0, 0, "Calculator UI (Terminal)");
    mvprintw(2, 0, "Type: digits/operators (+ - * / ( ) .)");
    mvprintw(3, 0, "Enter or '=' evaluate | Backspace delete | c clear | q quit");
    mvprintw(5, 0, "Expression: %s", expression.c_str());
    mvprintw(6, 0, "Result: %s", result.c_str());
    mvprintw(7, 0, "Error: %s", error.c_str());

    mvprintw(9, 0, "+---+---+---+---+");
    mvprintw(10, 0, "| 7 | 8 | 9 | / |");
    mvprintw(11, 0, "+---+---+---+---+");
    mvprintw(12, 0, "| 4 | 5 | 6 | * |");
    mvprintw(13, 0, "+---+---+---+---+");
    mvprintw(14, 0, "| 1 | 2 | 3 | - |");
    mvprintw(15, 0, "+---+---+---+---+");
    mvprintw(16, 0, "| 0 | . | = | + |");
    mvprintw(17, 0, "+---+---+---+---+");

    refresh();
}

void handle_evaluate(std::string* expression, std::string* result, std::string* error) {
    if (expression->empty()) {
        *error = "Expression is empty";
        return;
    }

    try {
        const double value = calculator::evaluate_expression(*expression);
        *result = format_double(value);
        *error = "";
        *expression = *result;
    } catch (const calculator::ParseError& ex) {
        *error = ex.what();
    } catch (const calculator::MathError& ex) {
        *error = ex.what();
    }
}

} // namespace

int main() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, true);
    curs_set(0);

    std::string expression;
    std::string result;
    std::string error;

    bool running = true;
    while (running) {
        draw_ui(expression, result, error);
        const int ch = getch();

        switch (ch) {
            case 'q':
            case 'Q':
                running = false;
                break;
            case 'c':
            case 'C':
                expression.clear();
                result.clear();
                error.clear();
                break;
            case KEY_BACKSPACE:
            case 127:
            case 8:
                if (!expression.empty()) {
                    expression.pop_back();
                }
                error.clear();
                break;
            case '\n':
            case KEY_ENTER:
            case '=':
                handle_evaluate(&expression, &result, &error);
                break;
            default:
                if (is_allowed_char(ch)) {
                    expression.push_back(static_cast<char>(ch));
                    error.clear();
                }
                break;
        }
    }

    endwin();
    return 0;
}
