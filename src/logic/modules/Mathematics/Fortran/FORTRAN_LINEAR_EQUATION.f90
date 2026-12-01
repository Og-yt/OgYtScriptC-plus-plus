MODULE fortran_linear_equation_module
    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_FLOAT
    USE, INTRINSIC :: IEEE_ARITHMETIC, ONLY: IEEE_VALUE, IEEE_QUIET_NAN
    IMPLICIT NONE

CONTAINS
    FUNCTION fortran_linear_equation_func(a, b, c, d) BIND(C, NAME="fortran_linear_equation_func") RESULT(answer)
        REAL(C_FLOAT), INTENT(IN) :: a, b, c, d
        REAL(C_FLOAT) :: answer

        IF (a == c) THEN
            answer = IEEE_VALUE(0.0_C_FLOAT, IEEE_QUIET_NAN)
        ELSE
            answer = (b - d) / (a - c)
        END IF
    END FUNCTION fortran_linear_equation_func
END MODULE fortran_linear_equation_module