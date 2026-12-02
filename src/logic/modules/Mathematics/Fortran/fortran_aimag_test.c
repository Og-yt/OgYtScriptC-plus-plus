#include <complex.h>
#include <math.h>
#include <stdio.h>

float fortran_aimag_func(const float _Complex *a);

int main(void)
{
    const float _Complex inputs[] = {2.0f + 3.5f * I, -4.0f - 2.25f * I, 7.0f + 0.0f * I};
    const float expected[] = {3.5f, -2.25f, 0.0f};
    for (unsigned int i = 0; i < sizeof(inputs) / sizeof(inputs[0]); ++i)
    {
        float result = fortran_aimag_func(&inputs[i]);
        if (!isfinite(result) || fabsf(result - expected[i]) > 1e-6f)
        {
            fprintf(stderr, "AIMAG case %u: expected %g, got %g\n", i, expected[i], result);
            return 1;
        }
    }
    puts("Fortran AIMAG tests passed.");
    return 0;
}
