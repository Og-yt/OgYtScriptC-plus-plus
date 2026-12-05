/*
 * Haskell Arithmetic FFI Header
 * C interface for Haskell arithmetic functions
 * 
 * This header provides C declarations for Haskell functions
 * that perform basic arithmetic operations (add, subtract, multiply, divide)
 */

#ifndef HASKELL_ARITHMETIC_H
#define HASKELL_ARITHMETIC_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/* ===================================================================
 * IO-based functions (original Haskell IO interface)
 * These are StablePtr wrapped versions
 * =================================================================== */

/* Addition: a + b (IO wrapper) */
float haskell_add(float a, float b);

/* Subtraction: a - b (IO wrapper) */
float haskell_subtract(float a, float b);

/* Multiplication: a * b (IO wrapper) */
float haskell_multiply(float a, float b);

/* Division: a / b (IO wrapper) */
float haskell_divide(float a, float b);

/* ===================================================================
 * Pure C-compatible functions (recommended)
 * These are simpler and more efficient for direct C calls
 * =================================================================== */

/* Pure Addition: a + b */
float haskell_add_pure(float a, float b);

/* Pure Subtraction: a - b */
float haskell_subtract_pure(float a, float b);

/* Pure Multiplication: a * b */
float haskell_multiply_pure(float a, float b);

/* Pure Division: a / b */
float haskell_divide_pure(float a, float b);

#ifdef __cplusplus
}
#endif

#endif /* HASKELL_ARITHMETIC_H */
