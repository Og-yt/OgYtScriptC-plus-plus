#include "Fortran.h"
#include <float.h>
#include <math.h>
#include <stdio.h>

static int check(double a, double b, int n, double expected, double tolerance)
{
    double result = fortran_integral_func(&a, &b, &n);
    if (!isfinite(result) || fabs(result - expected) > tolerance)
    {
        fprintf(stderr, "Integral [%g, %g] with n=%d: expected %.17g, got %.17g\n",
                a, b, n, expected, result);
        return 1;
    }
    return 0;
}

static int check_invalid(double a, double b, int n)
{
    double result = fortran_integral_func(&a, &b, &n);
    if (!isnan(result))
    {
        fprintf(stderr, "Expected NaN for integral [%g, %g] with n=%d; got %g\n",
                a, b, n, result);
        return 1;
    }
    return 0;
}

int main(void)
{
    const double pi = acos(-1.0);
    if (check(0.0, pi / 2.0, 1, pi / 4.0, 1e-14) ||
        check(0.0, pi, 10000, 2.0, 2e-8) ||
        check(pi, 0.0, 10000, -2.0, 2e-8) ||
        check(2.0, 2.0, 5, 0.0, 0.0) ||
        check_invalid(0.0, pi, 0) ||
        check_invalid(0.0, pi, -1) ||
        check_invalid(NAN, 1.0, 2) ||
        check_invalid(0.0, INFINITY, 2) ||
        check_invalid(-DBL_MAX, DBL_MAX, 2))
        return 1;
    puts("Fortran integral tests passed.");
    return 0;
}
