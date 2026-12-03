MODULE fortran_integral_module
    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_DOUBLE, C_INT
    USE, INTRINSIC :: IEEE_ARITHMETIC, ONLY: IEEE_VALUE, IEEE_QUIET_NAN, IEEE_IS_FINITE
    IMPLICIT NONE

CONTAINS
    FUNCTION f(a) RESULT(answer)
        REAL(C_DOUBLE), INTENT(IN) :: a
        REAL(C_DOUBLE) :: answer

        answer = sin(a)
    END FUNCTION f

    FUNCTION fortran_integral_func(a, b, n) &
        BIND(C, NAME="fortran_integral_func") RESULT(answer)

        REAL(C_DOUBLE), INTENT(IN) :: a, b
        INTEGER(C_INT), INTENT(IN) :: n
        REAL(C_DOUBLE) :: answer, h, total, point
        INTEGER(C_INT) :: i

        answer = IEEE_VALUE(0.0_C_DOUBLE, IEEE_QUIET_NAN)
        IF (n <= 0_C_INT .OR. .NOT. IEEE_IS_FINITE(a) .OR. .NOT. IEEE_IS_FINITE(b)) RETURN

        h = (b - a) / REAL(n, C_DOUBLE)
        IF (.NOT. IEEE_IS_FINITE(h)) RETURN
        total = 0.5_C_DOUBLE * (f(a) + f(b))

        DO i = 1, n - 1
            point = a + REAL(i, C_DOUBLE) * h
            IF (.NOT. IEEE_IS_FINITE(point)) RETURN
            total = total + f(point)
        END DO

        point = total * h
        IF (IEEE_IS_FINITE(point)) answer = point
    END FUNCTION fortran_integral_func
END MODULE fortran_integral_module