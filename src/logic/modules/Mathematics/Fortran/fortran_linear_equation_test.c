#include "Fortran.h"
#include <math.h>
#include <stdio.h>

int main(void)
{
    float a = 2.0f, b = 10.0f, c = 1.0f, d = 4.0f;
    float result = fortran_linear_equation_func(&a, &b, &c, &d);
    if (!isfinite(result) || fabsf(result - 6.0f) > 1e-6f)
    {
        fprintf(stderr, "Expected 6, got %g\n", result);
        return 1;
    }

    a = 0.5f;
    b = 1.0f;
    c = 2.0f;
    d = 4.0f;
    result = fortran_linear_equation_func(&a, &b, &c, &d);
    if (!isfinite(result) || fabsf(result - 2.0f) > 1e-6f)
    {
        fprintf(stderr, "Expected 2, got %g\n", result);
        return 1;
    }

    a = c;
    result = fortran_linear_equation_func(&a, &b, &c, &d);
    if (!isnan(result))
    {
        fprintf(stderr, "Expected NaN for no solution, got %g\n", result);
        return 1;
    }

    b = d;
    result = fortran_linear_equation_func(&a, &b, &c, &d);
    if (!isnan(result))
    {
        fprintf(stderr, "Expected NaN for infinitely many solutions, got %g\n", result);
        return 1;
    }

    puts("Fortran linear equation tests passed.");
    return 0;
}
