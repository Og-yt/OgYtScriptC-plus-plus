MODULE fortran_exp_module
    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_FLOAT
    IMPLICIT NONE

CONTAINS
    FUNCTION fortran_exp_func(a) BIND(C, NAME="fortran_exp_func") RESULT(answer)
        REAL(C_FLOAT), INTENT(IN) :: a
        REAL(C_FLOAT) :: answer

        answer = exp(a)
    END FUNCTION fortran_exp_func
END MODULE fortran_exp_module