#include "Fortran.h"
#include <float.h>
#include <math.h>
#include <stdio.h>

static int check(float a, float b, float c, int expected_status,
                 float expected1, float expected2)
{
    float root1, root2;
    int status = fortran_quadratic_equation_func(&a, &b, &c, &root1, &root2);
    if (status != expected_status)
    {
        fprintf(stderr, "Expected status %d, got %d\n", expected_status, status);
        return 1;
    }
    if (status == FORTRAN_QUADRATIC_TWO_ROOTS || status == FORTRAN_QUADRATIC_DOUBLE_ROOT)
    {
        if (!isfinite(root1) || !isfinite(root2) ||
            fabsf(root1 - expected1) > 1e-5f * fmaxf(fabsf(expected1), 1e-30f) ||
            fabsf(root2 - expected2) > 1e-5f * fmaxf(fabsf(expected2), 1e-30f))
        {
            fprintf(stderr, "Expected roots %g, %g; got %g, %g\n",
                    expected1, expected2, root1, root2);
            return 1;
        }
    }
    else if (!isnan(root1) || !isnan(root2))
    {
        fprintf(stderr, "Expected NaN outputs for status %d\n", status);
        return 1;
    }
    return 0;
}

int main(void)
{
    if (check(1.0f, -3.0f, 2.0f, FORTRAN_QUADRATIC_TWO_ROOTS, 1.0f, 2.0f) ||
        check(-1.0f, 3.0f, -2.0f, FORTRAN_QUADRATIC_TWO_ROOTS, 1.0f, 2.0f) ||
        check(1.0f, 2.0f, 1.0f, FORTRAN_QUADRATIC_DOUBLE_ROOT, -1.0f, -1.0f) ||
        check(1.0f, 0.0f, 0.0f, FORTRAN_QUADRATIC_DOUBLE_ROOT, 0.0f, 0.0f) ||
        check(1.0f, 1e8f, 1.0f, FORTRAN_QUADRATIC_TWO_ROOTS, -1e8f, -1e-8f) ||
        check(1.0f, 0.0f, 1.0f, FORTRAN_QUADRATIC_NO_REAL_ROOTS, 0.0f, 0.0f) ||
        check(0.0f, 1.0f, 1.0f, FORTRAN_QUADRATIC_NOT_QUADRATIC, 0.0f, 0.0f) ||
        check(NAN, 1.0f, 1.0f, FORTRAN_QUADRATIC_NONFINITE_INPUT, 0.0f, 0.0f) ||
        check(1e-38f, FLT_MAX, 0.0f, FORTRAN_QUADRATIC_ROOT_OUT_OF_RANGE, 0.0f, 0.0f))
        return 1;

    puts("Fortran quadratic equation tests passed.");
    return 0;
}
