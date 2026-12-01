MODULE fortran_cos_module
    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_FLOAT
    IMPLICIT NONE

CONTAINS
    FUNCTION fortran_cos_func(a) BIND(C, NAME="fortran_cos_func") RESULT(answer)
        REAL(C_FLOAT), INTENT(IN) :: a
        REAL(C_FLOAT) :: answer

        answer = cos(a)
    END FUNCTION fortran_cos_func
END MODULE fortran_cos_module