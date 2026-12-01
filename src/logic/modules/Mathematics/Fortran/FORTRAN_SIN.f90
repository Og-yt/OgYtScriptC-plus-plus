MODULE fortran_sin_module
    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_FLOAT
    IMPLICIT NONE

CONTAINS
    FUNCTION fortran_sin_func(a) BIND(C, NAME="fortran_sin_func") RESULT(answer)
        REAL(C_FLOAT), INTENT(IN) :: a
        REAL(C_FLOAT) :: answer

        answer = sin(a)
    END FUNCTION fortran_sin_func
END MODULE fortran_sin_module