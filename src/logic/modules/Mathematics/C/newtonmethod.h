#ifndef NEWTONMETHOD_H
#define NEWTONMETHOD_H

#include <cmath>

#define NEWTON 1e-5
#define NEWTON_TOLERANCE 1e-7
#define NEWTON_MAX_ITERATIONS 100

typedef struct
{
    double ROOT;
    int INTERATIONS;
    bool CONVERGED;
} NEWTONRESULT;

static inline bool numerical_derivative(double (*f)(double), double x)
{
    return (f(x + NEWTON) - f(x - NEWTON)) / (2.0 * NEWTON);
}

NEWTONRESULT __newton_method(double(*f)(double), double initial)
{
    NEWTONRESULT result = {initial, 0, false};

    double x = initial;

    for  (int i = 0; i < NEWTON_MAX_ITERATIONS; ++i)
    {
        double y = f(x);

        result.INTERATIONS = i;

        if (std::fabs(y) < NEWTON_TOLERANCE)
        {
            result.ROOT = x;
            result.CONVERGED = true;
            return result;
        }

        double derivative = numerical_derivative(f, x);

        if (derivative == 0.0)
        {
            break;
        }

        double next_x = x - y / derivative;

        result.INTERATIONS = i + 1;

        if (std::fabs(next_x - x) < NEWTON_TOLERANCE)
        {
            result.ROOT = next_x;
            result.CONVERGED = true;
            return result;
        }

        x = next_x;
    }

    result.ROOT = x;

    return result;
}

#endif // NEWTONMETHOD_H