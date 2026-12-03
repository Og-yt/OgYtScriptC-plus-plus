MODULE fortran_cubic_equation_module
    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_DOUBLE, C_INT
    USE, INTRINSIC :: IEEE_ARITHMETIC, ONLY: IEEE_IS_FINITE
    IMPLICIT NONE

CONTAINS
    FUNCTION f(a, b, c, d, x) RESULT(answer)
        REAL(C_DOUBLE), INTENT(IN) :: a, b, c, d, x
        REAL(C_DOUBLE) :: answer
        answer = ((a * x + b) * x + c) * x + d
    END FUNCTION f

    FUNCTION df(a, b, c, x) RESULT(answer)
        REAL(C_DOUBLE), INTENT(IN) :: a, b, c, x
        REAL(C_DOUBLE) :: answer
        answer = (3.0_C_DOUBLE * a * x + 2.0_C_DOUBLE * b) * x + c
    END FUNCTION df

    FUNCTION fortran_cubic_equation_func(a, b, c, d, initial_x, root, iterations) &
        BIND(C, NAME="fortran_cubic_equation_func") RESULT(status)
        REAL(C_DOUBLE), INTENT(IN) :: a, b, c, d, initial_x
        REAL(C_DOUBLE), INTENT(OUT) :: root
        INTEGER(C_INT), INTENT(OUT) :: iterations
        INTEGER(C_INT) :: status, i
        REAL(C_DOUBLE) :: x, grad, value, next_x
        REAL(C_DOUBLE), PARAMETER :: eps = 1.0E-9_C_DOUBLE, min_grad = 1.0E-12_C_DOUBLE
        INTEGER(C_INT), PARAMETER :: max_iter = 100_C_INT

        x = initial_x
        root = x
        iterations = 0_C_INT
        status = 3_C_INT
        IF (.NOT. IEEE_IS_FINITE(a) .OR. .NOT. IEEE_IS_FINITE(b) .OR. &
            .NOT. IEEE_IS_FINITE(c) .OR. .NOT. IEEE_IS_FINITE(d) .OR. &
            .NOT. IEEE_IS_FINITE(x)) RETURN

        DO i = 1, max_iter
            grad = df(a, b, c, x)
            IF (.NOT. IEEE_IS_FINITE(grad)) RETURN
            IF (ABS(grad) < min_grad) THEN
                status = 1_C_INT
                RETURN
            END IF

            value = f(a, b, c, d, x)
            IF (.NOT. IEEE_IS_FINITE(value)) RETURN
            next_x = x - value / grad
            IF (.NOT. IEEE_IS_FINITE(next_x)) RETURN
            iterations = i
            root = next_x

            IF (ABS(next_x - x) < eps) THEN
                status = 0_C_INT
                RETURN
            END IF
            x = next_x
        END DO

        status = 2_C_INT
    END FUNCTION fortran_cubic_equation_func
END MODULE fortran_cubic_equation_module