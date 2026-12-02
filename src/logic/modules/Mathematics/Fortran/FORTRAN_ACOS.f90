MODULE fortran_acos_module
    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_FLOAT
    IMPLICIT NONE

CONTAINS
    FUNCTION fortran_acos_func(a) BIND(C, NAME="fortran_acos_func") RESULT(answer)
        REAL(C_FLOAT), INTENT(IN) :: a
        REAL(C_FLOAT) :: answer

        answer = acos(a)
    END FUNCTION fortran_acos_func
END MODULE fortran_acos_module