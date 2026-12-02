#ifndef FORTRAN_H
#define FORTRAN_H

#ifdef __cplusplus
extern "C" {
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
float fortran_3power_func(float *a, float *b, float *c);

float fortran_sqrt(float *a);
float fortran_exp_func(float *a);
float fortran_log_func(float *a);
float fortran_log10_func(float *a);
float fortran_gamma_func(float *a);
float fortran_aimag_func(float *a);

#ifdef __cplusplus
}
#endif

#endif // FORTRAN_H