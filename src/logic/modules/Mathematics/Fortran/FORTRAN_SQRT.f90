MODULE fortran_sqrt_module
    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_FLOAT
    IMPLICIT NONE

CONTAINS
    FUNCTION fortran_sqrt(a) BIND(C, NAME="fortran_sqrt") RESULT(answer)
        REAL(C_FLOAT), INTENT(IN) :: a
        REAL(C_FLOAT) :: answer

        answer = sqrt(a)
    END FUNCTION fortran_sqrt
END MODULE fortran_sqrt_module