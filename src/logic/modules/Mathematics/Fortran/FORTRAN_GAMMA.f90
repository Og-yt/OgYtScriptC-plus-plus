MODULE fortran_gamma_module
    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_FLOAT
    IMPLICIT NONE

CONTAINS
    FUNCTION fortran_gamma_func(a) BIND(C, NAME="fortran_gamma_func") RESULT(answer)
        REAL(C_FLOAT), INTENT(IN) :: a
        REAL(C_FLOAT) :: answer

        answer = gamma(a)
    END FUNCTION fortran_gamma_func
END MODULE fortran_gamma_module