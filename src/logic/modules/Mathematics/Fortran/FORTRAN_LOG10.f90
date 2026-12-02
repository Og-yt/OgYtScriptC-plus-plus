MODULE fortran_log10_module
    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_FLOAT
    IMPLICIT NONE

CONTAINS
    FUNCTION fortran_log10_func(a) BIND(C, NAME="fortran_log10_func") RESULT(answer)
        REAL(C_FLOAT), INTENT(IN) :: a
        REAL(C_FLOAT) :: answer

        answer = log10(a)
    END FUNCTION fortran_log10_func
END MODULE fortran_log10_module