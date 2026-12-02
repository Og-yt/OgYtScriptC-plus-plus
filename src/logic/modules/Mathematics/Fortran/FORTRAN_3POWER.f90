MODULE fortran_3power_module
    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_FLOAT
    IMPLICIT NONE

CONTAINS
    FUNCTION fortran_3power_func(a, b, c) BIND(C, NAME="fortran_3power_func") RESULT(answer)
        REAL(C_FLOAT), INTENT(IN) :: a
        REAL(C_FLOAT), INTENT(IN) :: b
        REAL(C_FLOAT), INTENT(IN) :: c
        REAL(C_FLOAT) :: answer

        answer = a ** (b ** c)
    END FUNCTION fortran_3power_func
END MODULE fortran_3power_module