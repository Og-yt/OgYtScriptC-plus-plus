MODULE fortran_quotient_module
    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_FLOAT
    IMPLICIT NONE

CONTAINS
    FUNCTION fortran_quotient_func(a, b) BIND(C, NAME="fortran_quotient_func") RESULT(answer)
        REAL(C_FLOAT), INTENT(IN) :: a
        REAL(C_FLOAT), INTENT(IN) :: b
        REAL(C_FLOAT) :: answer

        answer = a / b
    END FUNCTION fortran_quotient_func
END MODULE fortran_quotient_module
