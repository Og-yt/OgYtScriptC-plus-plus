MODULE fortran_tan_module
    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_FLOAT
    IMPLICIT NONE

CONTAINS
    FUNCTION fortran_tan_func(a) BIND(C, NAME="fortran_tan_func") RESULT(answer)
        REAL(C_FLOAT), INTENT(IN) :: a
        REAL(C_FLOAT) :: answer

        answer = tan(a)
    END FUNCTION fortran_tan_func
END MODULE fortran_tan_module