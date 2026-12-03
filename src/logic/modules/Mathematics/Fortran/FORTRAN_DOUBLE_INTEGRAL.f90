MODULE fortran_double_integral_module
    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_DOUBLE, C_INT
    USE, INTRINSIC :: IEEE_ARITHMETIC, ONLY: IEEE_QUIET_NAN, IEEE_VALUE, IEEE_IS_FINITE
    IMPLICIT NONE

CONTAINS
    FUNCTION f(a) RESULT(answer)
        REAL(C_DOUBLE), INTENT(IN) :: a
        REAL(C_DOUBLE) :: answer

        answer = sin(a)
    END FUNCTION f

    FUNCTION ff(x, y) RESULT(answer)
        REAL(C_DOUBLE), INTENT(IN) :: x, y
        REAL(C_DOUBLE) :: answer

        answer = x * y
    END FUNCTION ff

    FUNCTION double_integral_func(minX, maxX, minY, maxY, n) &
        BIND(C, NAME="fortran_double_integral_func") RESULT(answer)

        REAL(C_DOUBLE), INTENT(IN) :: minX, maxX, minY, maxY
        INTEGER(C_INT), INTENT(IN) :: n
        REAL(C_DOUBLE) :: answer, h1, h2, total, point1, point2
        INTEGER(C_INT) :: i, j

        answer = IEEE_VALUE(0.0_C_DOUBLE, IEEE_QUIET_NAN)
        IF (n <= 0_C_INT .OR. .NOT. IEEE_IS_FINITE(minX) .OR. .NOT. IEEE_IS_FINITE(maxX)) RETURN
        IF (n <= 0_C_INT .OR. .NOT. IEEE_IS_FINITE(minY) .OR. .NOT. IEEE_IS_FINITE(maxY)) RETURN

        h1 = (maxX - minX) / REAL(n, C_DOUBLE)
        h2 = (maxY - minY) / REAL(n, C_DOUBLE)
        IF (.NOT. IEEE_IS_FINITE(h1)) RETURN
        IF (.NOT. IEEE_IS_FINITE(h2)) RETURN
        total = 0.5_C_DOUBLE * (f(minX) + f(maxX))

        DO i = 1, n - 1
            point1 = maxX + REAL(i, C_DOUBLE) * h1
            DO j = 1, n - 1
                point2 = maxY + REAL(j, C_DOUBLE) * h2
                IF (.NOT. IEEE_IS_FINITE(point1)) RETURN
                total = total + ff(point1, point2)
            END DO
        END DO

        answer = total * h1 * h2
        IF (IEEE_IS_FINITE(point1)) answer = point1 * point2

    END FUNCTION double_integral_func
END MODULE fortran_double_integral_module