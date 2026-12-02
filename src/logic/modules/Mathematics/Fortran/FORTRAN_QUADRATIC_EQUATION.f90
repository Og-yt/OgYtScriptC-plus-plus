MODULE fortran_quadratic_equation_module
    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_FLOAT, C_DOUBLE, C_INT
    USE, INTRINSIC :: IEEE_ARITHMETIC, ONLY: IEEE_VALUE, IEEE_QUIET_NAN, IEEE_IS_FINITE
    IMPLICIT NONE

CONTAINS
    FUNCTION fortran_quadratic_equation_func(a, b, c, root1, root2) &
        BIND(C, NAME="fortran_quadratic_equation_func") RESULT(status)
        REAL(C_FLOAT), INTENT(IN) :: a, b, c
        REAL(C_FLOAT), INTENT(OUT) :: root1, root2
        INTEGER(C_INT) :: status
        REAL(C_DOUBLE) :: da, db, dc, discriminant, q, x1, x2

        root1 = IEEE_VALUE(0.0_C_FLOAT, IEEE_QUIET_NAN)
        root2 = root1

        IF (.NOT. IEEE_IS_FINITE(a) .OR. .NOT. IEEE_IS_FINITE(b) .OR. .NOT. IEEE_IS_FINITE(c)) THEN
            status = 4_C_INT
            RETURN
        END IF
        IF (a == 0.0_C_FLOAT) THEN
            status = 3_C_INT
            RETURN
        END IF

        da = REAL(a, C_DOUBLE)
        db = REAL(b, C_DOUBLE)
        dc = REAL(c, C_DOUBLE)
        discriminant = db * db - 4.0_C_DOUBLE * da * dc
        IF (discriminant < 0.0_C_DOUBLE) THEN
            status = 2_C_INT
            RETURN
        ELSE IF (discriminant == 0.0_C_DOUBLE) THEN
            x1 = -db / (2.0_C_DOUBLE * da)
            x2 = x1
            status = 1_C_INT
        ELSE
            q = -0.5_C_DOUBLE * (db + SIGN(SQRT(discriminant), db))
            x1 = q / da
            x2 = dc / q
            status = 0_C_INT
        END IF

        IF (ABS(x1) > REAL(HUGE(0.0_C_FLOAT), C_DOUBLE) .OR. &
            ABS(x2) > REAL(HUGE(0.0_C_FLOAT), C_DOUBLE)) THEN
            status = 5_C_INT
            RETURN
        END IF

        root1 = REAL(MIN(x1, x2), C_FLOAT)
        root2 = REAL(MAX(x1, x2), C_FLOAT)
    END FUNCTION fortran_quadratic_equation_func
END MODULE fortran_quadratic_equation_module