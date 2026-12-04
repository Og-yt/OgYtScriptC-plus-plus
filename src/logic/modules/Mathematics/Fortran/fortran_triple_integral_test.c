#include "Fortran.h"
#include <float.h>
#include <math.h>
#include <stdio.h>

static int check(double x1, double x2, double y1, double y2,
                 double z1, double z2, int n, double expected)
{
    double result = fortran_triple_integral_func(&x1, &x2, &y1, &y2, &z1, &z2, &n);
    if (!isfinite(result) || fabs(result - expected) > 1e-10)
    {
        fprintf(stderr, "n=%d: expected %.17g, got %.17g\n", n, expected, result);
        return 1;
    }
    return 0;
}

static int check_invalid(double x1, double x2, double y1, double y2,
                         double z1, double z2, int n)
{
    double result = fortran_triple_integral_func(&x1, &x2, &y1, &y2, &z1, &z2, &n);
    if (!isnan(result))
    {
        fprintf(stderr, "Expected NaN, got %.17g\n", result);
        return 1;
    }
    return 0;
}

int main(void)
{
    if (check(0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 1, 0.125) ||
        check(1.0, 3.0, 2.0, 4.0, -1.0, 3.0, 4, 96.0) ||
        check(3.0, 1.0, 2.0, 4.0, -1.0, 3.0, 4, -96.0) ||
        check(-1.0, 1.0, 0.0, 1.0, 0.0, 1.0, 3, 0.0) ||
        check(1.0, 1.0, 2.0, 4.0, -1.0, 3.0, 2, 0.0) ||
        check_invalid(0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0) ||
        check_invalid(0.0, 1.0, 0.0, 1.0, 0.0, 1.0, -1) ||
        check_invalid(0.0, 1.0, NAN, 1.0, 0.0, 1.0, 2) ||
        check_invalid(0.0, 1.0, 0.0, 1.0, 0.0, INFINITY, 2) ||
        check_invalid(-DBL_MAX, DBL_MAX, 0.0, 1.0, 0.0, 1.0, 2) ||
        check_invalid(1e200, 2e200, 1e200, 2e200, 1e200, 2e200, 1))
        return 1;
    puts("Fortran triple integral tests passed.");
    return 0;
}
