#include "../../Mathematics.hpp"

#include <cmath>
#include <iostream>

int main()
{
    std::map<std::string, double> doubles{{"point", 1.5}, {"step", 0.01}};
    std::map<std::string, int> ints{{"integer_point", -2}};
    std::string errors;
    Glib::RefPtr<Gtk::TextBuffer> buffer;

    if (!Math::handle_math_double_differentiate(
            "double result = MathDoubleDifferentiate(cubic, point, step);",
            doubles, ints, 1, errors, buffer, true) ||
        std::abs(doubles.at("result") - 9.0) > 1e-8 ||
        !Math::handle_math_double_differentiate(
            "double negative = MathDoubleDifferentiate(cubic, integer_point, -0.01);",
            doubles, ints, 1, errors, buffer, true) ||
        std::abs(doubles.at("negative") + 12.0) > 1e-8)
    {
        std::cerr << "Second derivative failed: " << errors << '\n';
        return 1;
    }

    const char *invalid_calls[] = {
        "double bad = MathDoubleDifferentiate(unknown, 1, 0.01);",
        "double bad = MathDoubleDifferentiate(cubic, missing, 0.01);",
        "double bad = MathDoubleDifferentiate(cubic, 1junk, 0.01);",
        "double bad = MathDoubleDifferentiate(cubic, 1e999, 0.01);",
        "double bad = MathDoubleDifferentiate(cubic, 1, 0);",
        "double bad = MathDoubleDifferentiate(cubic, 1, nan);",
        "double bad = MathDoubleDifferentiate(cubic, 1e20, 0.01);",
        "double bad = MathDoubleDifferentiate(cubic, 1, 1e200);",
        "double bad = MathDoubleDifferentiate(cubic, 1e104, 1e102);",
        "double bad = MathDoubleDifferentiate(cubic, 1);"
    };
    for (const char *call : invalid_calls)
    {
        errors.clear();
        if (Math::handle_math_double_differentiate(call, doubles, ints, 1, errors, buffer, true) ||
            errors.empty() || doubles.count("bad") != 0)
        {
            std::cerr << "Invalid second derivative accepted: " << call << '\n';
            return 1;
        }
    }

    errors.clear();
    if (Math::handle_math_double_differentiate(
            "double bad = MathDoubleDifferentiate(cubic, 1, 0.01);",
            doubles, ints, 1, errors, buffer, false) || errors.empty())
    {
        std::cerr << "Missing math import accepted\n";
        return 1;
    }

    std::cout << "Second derivative handler checks passed\n";
}
