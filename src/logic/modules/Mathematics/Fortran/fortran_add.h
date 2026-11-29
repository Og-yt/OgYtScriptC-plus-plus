/*
 * fortran_add.h
 * 
 * Header file for Fortran DLL functions
 * This provides C/C++ interface to call Fortran functions
 */

#ifndef FORTRAN_ADD_H
#define FORTRAN_ADD_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Fortran ADD Subroutine
 * 
 * Performs addition of two floating-point numbers.
 * This is a subroutine version that returns result via pointer.
 * 
 * @param a       Pointer to first operand (float)
 * @param b       Pointer to second operand (float)
 * @param result  Pointer to result location (float)
 * 
 * Example:
 *   float a = 10.5f;
 *   float b = 20.3f;
 *   float result = 0.0f;
 *   fortran_add(&a, &b, &result);
 *   printf("Result: %f\n", result);
 */
void fortran_add(float *a, float *b, float *result);

/**
 * Fortran ADD Function
 * 
 * Performs addition of two floating-point numbers.
 * This is a function version that returns result via return value.
 * 
 * @param a  Pointer to first operand (float)
 * @param b  Pointer to second operand (float)
 * @return   Sum of a and b
 * 
 * Example:
 *   float a = 10.5f;
 *   float b = 20.3f;
 *   float result = fortran_add_func(&a, &b);
 *   printf("Result: %f\n", result);
 */
float fortran_add_func(float *a, float *b);

#ifdef __cplusplus
}
#endif

#endif /* FORTRAN_ADD_H */
