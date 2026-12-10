#ifndef DICHOTOMY_H
#define DICHOTOMY_H

#include <cmath>

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

double __dichotomy(int a, int b, int max_iterations, int tolerance, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    double c = a;

    double fa = a * a - 2.0;
    double fb = b * b - 2.0;

    if (fa * fb >= 0.0)
    {
        result_text += ErrorLogic::build_msg(line_num, "Invalid interval for MathDichotomy: f(a) and f(b) must have opposite signs");
        ErrorLogic::highlight_line(buffer, line_num);
        return false;
    }

    for (int i = 0; i < max_iterations; ++i)
    {
        c = a + (b - a) / 2.0;
        double fc = c * c - 2.0;

        if (std::fabs(fc) < tolerance || (b - a) / 2.0 < tolerance)
        {
            break;
        }

        if ((fa * fc) < 0.0)
        {
            b = c;
            fb = fc;
        }
        else
        {
            a = c;
            fa = fc;
        }
    }

    if (!std::isfinite(c))
    {
        result_text += ErrorLogic::build_msg(line_num, "MathDichotomy: Non-finite result");
        ErrorLogic::highlight_line(buffer, line_num);
        return false;
    }
}

#endif // DICHITOMY_H