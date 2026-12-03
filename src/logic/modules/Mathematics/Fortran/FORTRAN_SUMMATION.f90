MODULE fortran_summation_module
    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_INT
    IMPLICIT NONE

CONTAINS
    FUNCTION fortran_summation_func(a) BIND(C, NAME="fortran_summation_func") RESULT(answer)
        INTEGER(C_INT), INTENT(IN) :: a
        INTEGER(C_INT) :: answer, point

        INTEGER(C_INT) :: i

        DO i = 1, a - 1
            point = point + i
        END DO

        answer = point
    END FUNCTION fortran_summation_func
END MODULE fortran_summation_module
