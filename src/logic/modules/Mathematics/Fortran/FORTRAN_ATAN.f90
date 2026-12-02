MODULE fortran_atan_module
    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_FLOAT
    IMPLICIT NONE

CONTAINS
    FUNCTION fortran_atan_func(a) BIND(C, NAME="fortran_atan_func") RESULT(answer)
        REAL(C_FLOAT), INTENT(IN) :: a
        REAL(C_FLOAT) :: answer

        answer = atan(a)
    END FUNCTION
END MODULE fortran_atan_module