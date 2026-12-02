MODULE fortran_log_module
    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_FLOAT
    IMPLICIT NONE

CONTAINS
    FUNCTION fortran_log_func(a) BIND(C, NAME="fortran_log_func") RESULT(answer)
        REAL(C_FLOAT), INTENT(IN) :: a
        REAL(C_FLOAT) :: answer

        answer = log(a)
    END FUNCTION fortran_log_func
END MODULE fortran_log_module