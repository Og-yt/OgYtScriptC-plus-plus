MODULE fortran_asin_module
    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_FLOAT
    IMPLICIT NONE

CONTAINS
    FUNCTION fortran_asin_func(a) BIND(C, NAME="fortran_asin_func") RESULT(answer)
        REAL(C_FLOAT), INTENT(IN) :: a
        REAL(C_FLOAT) :: answer

        answer = asin(a)
    END FUNCTION fortran_asin_func
END MODULE fortran_asin_module