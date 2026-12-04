#ifndef FORTRANADD_H
#define FORTRANADD_H

#include "f90module.h"

namespace __f90__
{
    static float __f90_add(float a, float b)
    {
        return fortran_add_func(&a, &b);
    }

    static float __f90_sub(float a, float b)
    {
        return fortran_subtract_func(&a, &b);
    }

    static float __f90_product(float a, float b)
    {
        return fortran_multiply_func(&a, &b);
    }

    static float __f90_quotient_func(float a, float b)
    {
        return fortran_quotient_func(&a, &b);
    }

    static float __f90_power_func(float a, float b)
    {
        return fortran_power_func(&a, &b);
    }

    static float __f90_sin_func(float a)
    {
        return fortran_sin_func(&a);
    }

    static float __f90_cos_func(float a)
    {
        return fortran_cos_func(&a);
    }

    static float __f90_tan_func(float a)
    {
        return fortran_tan_func(&a);
    }

    static float __f90_asin_func(float a)
    {
        return fortran_asin_func(&a);
    }

    static float __f90_acos_func(float a)
    {
        return fortran_acos_func(&a);
    }

    static float __f90_atan_func(float a)
    {
        return fortran_atan_func(&a);
    }

    static float __f90_linear_equation_func(float a, float b, float c, float d)
    {
        return fortran_linear_equation_func(&a, &b, &c, &d);
    }

    static float __f90_quadratic_equation_func(float a, float b, float c, float r1, float r2)
    {
        return fortran_quadratic_equation_func(&a, &b, &c, &r1, &r2);
    }

    static double __f90_cubic_equation_func(double a, double b, double c, double d, double x, double root, int iterations)
    {
        return fortran_cubic_equation_func(&a, &b, &c, &d, &x, &root, &iterations);
    }

    static float __f90_3power(float a, float b, float c)
    {
        return fortran_3power_func(&a, &b, &c);
    }

    static float __f90_sqrt(float a)
    {
        return fortran_sqrt(&a);
    }

    static float __f90_exp(float a)
    {
        return fortran_exp_func(&a);
    }

    static float __f90_log(float a)
    {
        return fortran_log_func(&a);
    }

    static float __f90_log10(float a)
    {
        return fortran_log10_func(&a);
    }

    static float __f90_gamma(float a)
    {
        return fortran_gamma_func(&a);
    }

    static float __f90_aimag(float a)
    {
        return fortran_aimag_func(&a);
    }

    static double __f90_integral(double a, double b, int n)
    {
        return fortran_integral_func(&a, &b, &n);
    }

    static double __f90_double_integral(double a, double b, double c, double d, int n)
    {
        return fortran_double_integral_func(&a, &b, &c, &d, &n);
    }

    static double __f90_triple_integral(double a, double b, double c, double d, double e, double f, int n)
    {
        return fortran_triple_integral_func(&a, &b, &c, &d, &e, &f, &n);
    }

    static int __f90_summation(int a)
    {
        return fortran_summation_func(&a);
    }

    static double __f90_differentiate(double (*func)(double, double, double), double x1, double h, double x2, double x3)
    {
        return fortran_differentiate_func(func, x1, h, x2, x3);
    }
}

#endif // FORTRANADD_H