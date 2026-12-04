#ifndef FORTRAN_H
#define FORTRAN_H

#ifdef __cplusplus
extern "C"
{
#endif

    float fortran_add_func(float *a, float *b);
    float fortran_subtract_func(float *a, float *b);
    float fortran_multiply_func(float *a, float *b);
    float fortran_quotient_func(float *a, float *b);
    float fortran_power_func(float *a, float *b);
    float fortran_sin_func(float *a);
    float fortran_cos_func(float *a);
    float fortran_tan_func(float *a);
    float fortran_asin_func(float *a);
    float fortran_acos_func(float *a);
    float fortran_atan_func(float *a);
    float fortran_linear_equation_func(float *a, float *b, float *c, float *d);
    enum
    {
        FORTRAN_QUADRATIC_TWO_ROOTS = 0,
        FORTRAN_QUADRATIC_DOUBLE_ROOT = 1,
        FORTRAN_QUADRATIC_NO_REAL_ROOTS = 2,
        FORTRAN_QUADRATIC_NOT_QUADRATIC = 3,
        FORTRAN_QUADRATIC_NONFINITE_INPUT = 4,
        FORTRAN_QUADRATIC_ROOT_OUT_OF_RANGE = 5
    };
    int fortran_quadratic_equation_func(const float *a, const float *b, const float *c, float *root1, float *root2);
    enum
    {
        FORTRAN_CUBIC_CONVERGED = 0,
        FORTRAN_CUBIC_SMALL_DERIVATIVE = 1,
        FORTRAN_CUBIC_NOT_CONVERGED = 2,
        FORTRAN_CUBIC_NONFINITE = 3
    };
    int fortran_cubic_equation_func(const double *a, const double *b, const double *c, const double *d, const double *initial_x, double *root, int *iterations);
    double fortran_integral_func(const double *a, const double *b, const int *n);
    double fortran_double_integral_func(const double *minX, const double *maxX, const double *minY, const double *maxY, int *n);
    double fortran_triple_integral_func(const double *minX, const double *maxX, const double *minY, const double *maxY, const double *minZ, const double *maxZ, const int *n);
    float fortran_3power_func(float *a, float *b, float *c);

    float fortran_sqrt(float *a);
    float fortran_exp_func(float *a);
    float fortran_log_func(float *a);
    float fortran_log10_func(float *a);
    float fortran_gamma_func(float *a);
    float fortran_aimag_func(float *a);

    int fortran_summation_func(int *a);

    double fortran_differentiate_func(double (*func)(double, double, double), double x, double h, double x1, double x2);

#ifdef __cplusplus
}
#endif

#endif // FORTRAN_H