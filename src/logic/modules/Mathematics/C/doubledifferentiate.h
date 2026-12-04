#ifndef DOUBLEDIFFERENTIATE_H
#define DOUBLEDIFFERENTIATE_H

static inline double double_differentiate_cubic(double x)
{
    return x * x * x;
}

static inline double double_differentiate(double (*func)(double), double x, double h)
{
    return (
               func(x + h) - 2.0 * func(x) + func(x - h)) /
           (h * h);
}

#endif // DOUBLEDIFFERENTIATE_H