#ifndef DIFFERENTIATE_H
#define DIFFERENTIATE_H

static inline double differentiate_quadratic(double x, double x1, double x2)
{
    return x * x + x1 * x + x2;
}

static inline double differentiate(double (*func)(double, double, double),
                                   double x, double h, double x1, double x2)
{
    return (func(x + h, x1, x2) - func(x - h, x1, x2)) / (2.0 * h);
}

#endif // DIFFERENTIATE_H