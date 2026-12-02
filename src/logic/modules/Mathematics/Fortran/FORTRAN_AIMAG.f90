MODULE fortran_aimag_module
    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_FLOAT, C_FLOAT_COMPLEX
    IMPLICIT NONE

CONTAINS
    FUNCTION fortran_aimag_func(a) BIND(C, NAME="fortran_aimag_func") RESULT(answer)
        COMPLEX(C_FLOAT_COMPLEX), INTENT(IN) :: a
        REAL(C_FLOAT) :: answer

        answer = aimag(a)
    END FUNCTION fortran_aimag_func
END MODULE fortran_aimag_module