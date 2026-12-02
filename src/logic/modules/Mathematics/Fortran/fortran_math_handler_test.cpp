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

    std::cout << "Fortran handler checks passed\n";
    return 0;
}
