#include "src/ui/ui.hpp"
#include <cmath>
#include <iostream>

int main()
{
    std::map<std::string, double> doubles{{"base", 9.0}, {"fraction", 0.5}};
    std::map<std::string, int> ints{{"exponent", 2}};
    std::string errors;
    Glib::RefPtr<Gtk::TextBuffer> buffer;

    if (!Math::Fortran::handle_f90_math_power("double p = F90MathPower(base, fraction);", doubles, ints, 1, errors, buffer, true) ||
        std::abs(doubles.at("p") - 3.0) > 1e-5 ||
        !Math::Fortran::handle_f90_math_power("double q = F90MathPower(2, exponent);", doubles, ints, 1, errors, buffer, true) ||
        std::abs(doubles.at("q") - 4.0) > 1e-5 ||
        !Math::Fortran::handle_f90_math_sin("double s = F90MathSin(fraction);", doubles, ints, 1, errors, buffer, true) ||
        std::abs(doubles.at("s") - std::sin(0.5)) > 1e-5 ||
        !Math::Fortran::handle_f90_math_sin("double t = F90MathSin(0);", doubles, ints, 1, errors, buffer, true) ||
        doubles.at("t") != 0.0 ||
        !Math::Fortran::handle_f90_math_3power("double cube = F90Math3Power(2, 3, 2);", doubles, ints, 1, errors, buffer, true) ||
        std::abs(doubles.at("cube") - 512.0) > 1e-5)
    {
        std::cerr << "Numeric handler check failed: " << errors << "\n";
        return 1;
    }

    if (Math::Fortran::handle_f90_math_power("double bad = F90MathPower(2);", doubles, ints, 1, errors, buffer, true) ||
        errors.find("F90MathPower") == std::string::npos)
        return 2;
    errors.clear();
    if (Math::Fortran::handle_f90_math_sin("double bad = F90MathSin(1, 2);", doubles, ints, 1, errors, buffer, true) ||
        errors.find("F90MathSin") == std::string::npos)
        return 3;
    errors.clear();
    if (Math::Fortran::handle_f90_math_sin("double bad = F90MathSin(missing);", doubles, ints, 1, errors, buffer, true) ||
        errors.find("missing") == std::string::npos)
        return 4;
    errors.clear();
    if (Math::Fortran::handle_f90_math_power("double bad = F90MathPower(2, 3);", doubles, ints, 1, errors, buffer, false) ||
        errors.empty())
        return 5;

    errors.clear();
    doubles["point"] = 1.25;
    doubles["step"] = 0.01;
    if (!Math::Fortran::handle_f90_math_differentiate(
            "double derivative = F90MathDifferentiate(quadratic, point, step, fraction, exponent);",
            doubles, ints, 1, errors, buffer, true) ||
        std::abs(doubles.at("derivative") - 3.0) > 1e-10 ||
        !Math::Fortran::handle_f90_math_differentiate(
            "double negative = F90MathDifferentiate(quadratic, -1.5, -0.01, 0.25, 4.5);",
            doubles, ints, 1, errors, buffer, true) ||
        std::abs(doubles.at("negative") + 2.75) > 1e-10)
    {
        std::cerr << "Differentiation handler failed: " << errors << '\n';
        return 6;
    }

    const char *invalid_differentiation[] = {
        "double bad = F90MathDifferentiate(unknown, 1, 0.01, 2, 3);",
        "double bad = F90MathDifferentiate(quadratic, missing, 0.01, 2, 3);",
        "double bad = F90MathDifferentiate(quadratic, 1junk, 0.01, 2, 3);",
        "double bad = F90MathDifferentiate(quadratic, 1e999, 0.01, 2, 3);",
        "double bad = F90MathDifferentiate(quadratic, 1, 0, 2, 3);",
        "double bad = F90MathDifferentiate(quadratic, 1, nan, 2, 3);",
        "double bad = F90MathDifferentiate(quadratic, 1e20, 0.01, 2, 3);",
        "double bad = F90MathDifferentiate(quadratic, 1, 0.01, 1e308, 1e308);",
        "double bad = F90MathDifferentiate(quadratic, 1, 0.01, 2);"
    };
    for (const char *call : invalid_differentiation)
    {
        errors.clear();
        if (Math::Fortran::handle_f90_math_differentiate(call, doubles, ints, 1, errors, buffer, true) ||
            errors.empty() || doubles.count("bad") != 0)
        {
            std::cerr << "Invalid differentiation accepted: " << call << '\n';
            return 7;
        }
    }
    errors.clear();
    if (Math::Fortran::handle_f90_math_differentiate(
            "double bad = F90MathDifferentiate(quadratic, 1, 0.01, 2, 3);",
            doubles, ints, 1, errors, buffer, false) || errors.empty())
        return 8;

    errors.clear();
    if (!Math::handle_math_differentiate("double c_result = MathDifferentiate(point, fraction, exponent);",
                                          doubles, ints, 1, errors, buffer, true) ||
        std::abs(doubles.at("c_result") - 3.0) > 1e-10)
        return 9;
    errors.clear();
    if (Math::handle_math_differentiate("double bad = MathDifferentiate(1junk, 0.5, 2);",
                                        doubles, ints, 1, errors, buffer, true) || errors.empty())
        return 10;

    std::cout << "Fortran handler checks passed\n";
    return 0;
}
