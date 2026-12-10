#ifndef SIMPSONSMETHOD_H
#define SIMPSONSMETHOD_H

#include <cmath>

double __simpsons_method(int a_val, int b_val, int sub_val)
{
    double h = (b_val - a_val) / static_cast<double>(sub_val);
    double integral_sum = 0.0;

    for (long long i = 0; i <= sub_val; ++i)
    {
        double x = a_val + i * h;
        double fx = x * x;

        if (i == 0 || i == sub_val)
        {
            integral_sum += fx;
        }
        else if (i % 2 != 0)
        {
            integral_sum += 4.0 * fx;
        }
        else
        {
            integral_sum += 2.0 * fx;
        }
    }

    double result = (h / 3.0) * integral_sum;
    return result;
}

#endif // SIMPSONSMETHOD_H