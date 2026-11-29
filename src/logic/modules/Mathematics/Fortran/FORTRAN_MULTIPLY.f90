MODULE fortran_multiply_module
    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_FLOAT
    IMPLICIT NONE

CONTAINS
    FUNCTION fortran_multiply_func(a, b) BIND(C, NAME="fortran_multiply_func") RESULT(answer)
        REAL(C_FLOAT), INTENT(IN) :: a
        REAL(C_FLOAT), INTENT(IN) :: b
        REAL(C_FLOAT) :: answer

        answer = a * b
    END FUNCTION fortran_multiply_func
END MODULE fortran_multiply_module
