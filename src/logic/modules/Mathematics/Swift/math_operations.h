#ifndef SWIFT_MATH_OPERATIONS_H
#define SWIFT_MATH_OPERATIONS_H

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32)
#define SWIFT_MATH_API __declspec(dllimport)
#else
#define SWIFT_MATH_API
#endif

SWIFT_MATH_API double swift_math_add(double lhs, double rhs);
SWIFT_MATH_API double swift_math_subtract(double lhs, double rhs);
SWIFT_MATH_API double swift_math_multiply(double lhs, double rhs);
/* Division uses IEEE-754 behavior when rhs is zero (infinity or NaN). */
SWIFT_MATH_API double swift_math_divide(double lhs, double rhs);
SWIFT_MATH_API int swift_math_modulo(int lhs, int rhs);

#ifdef __cplusplus
}
#endif

#endif
