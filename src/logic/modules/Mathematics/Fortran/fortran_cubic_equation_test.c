#include "Fortran.h"
#include <float.h>
#include <math.h>
#include <stdio.h>

int main(void)
{
    double a = 1.0, b = -3.0, c = 2.0, d = -5.0, initial = 2.0;
    double root;
    int iterations;
    int status = fortran_cubic_equation_func(&a, &b, &c, &d, &initial, &root, &iterations);
    if (status != FORTRAN_CUBIC_CONVERGED || !isfinite(root) ||
        fabs(((a * root + b) * root + c) * root + d) > 1e-8 ||
        fabs(root - 2.9041608591349206) > 1e-12 || iterations != 8)
    {
        fprintf(stderr, "Example failed: status %d, root %.17g, iterations %d\n", status, root, iterations);
        return 1;
    }

    b = 0.0;
    c = 0.0;
    d = -1.0;
    initial = 0.0;
    status = fortran_cubic_equation_func(&a, &b, &c, &d, &initial, &root, &iterations);
    if (status != FORTRAN_CUBIC_SMALL_DERIVATIVE || root != 0.0 || iterations != 0)
    {
        fprintf(stderr, "Small-derivative handling failed\n");
        return 1;
    }

    c = -2.0;
    d = 2.0;
    status = fortran_cubic_equation_func(&a, &b, &c, &d, &initial, &root, &iterations);
    if (status != FORTRAN_CUBIC_NOT_CONVERGED || root != 0.0 || iterations != 100)
    {
        fprintf(stderr, "Non-convergence handling failed\n");
        return 1;
    }

    initial = NAN;
    status = fortran_cubic_equation_func(&a, &b, &c, &d, &initial, &root, &iterations);
    if (status != FORTRAN_CUBIC_NONFINITE || !isnan(root) || iterations != 0)
    {
        fprintf(stderr, "Non-finite input handling failed\n");
        return 1;
    }

    a = DBL_MAX;
    initial = 2.0;
    status = fortran_cubic_equation_func(&a, &b, &c, &d, &initial, &root, &iterations);
    if (status != FORTRAN_CUBIC_NONFINITE || root != initial || iterations != 0)
    {
        fprintf(stderr, "Non-finite intermediate handling failed\n");
        return 1;
    }

    puts("Fortran cubic equation tests passed.");
    return 0;
}
