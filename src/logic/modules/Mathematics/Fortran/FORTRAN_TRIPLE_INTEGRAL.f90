MODULE fortran_triple_integral_module
    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_DOUBLE, C_INT, C_INT64_T
    USE, INTRINSIC :: IEEE_ARITHMETIC, ONLY: IEEE_VALUE, IEEE_QUIET_NAN, IEEE_IS_FINITE
    IMPLICIT NONE

CONTAINS
    FUNCTION ff(x, y, z) RESULT(answer)
        REAL(C_DOUBLE), INTENT(IN) :: x, y, z
        REAL(C_DOUBLE) :: answer

        answer = x * y * z
    END FUNCTION ff

    FUNCTION fortran_triple_integral_func(minX, maxX, minY, maxY, minZ, maxZ, n) &
        BIND(C, NAME="fortran_triple_integral_func") RESULT(answer)

        REAL(C_DOUBLE), INTENT(IN) :: minX, maxX, minY, maxY, minZ, maxZ
        INTEGER(C_INT), INTENT(IN) :: n
        REAL(C_DOUBLE) :: answer, h1, h2, h3, total, point1, point2, point3
        REAL(C_DOUBLE) :: weight1, weight2, weight3, term, result
        INTEGER(C_INT64_T) :: i, j, k

        answer = IEEE_VALUE(0.0_C_DOUBLE, IEEE_QUIET_NAN)
        IF (n <= 0_C_INT .OR. .NOT. IEEE_IS_FINITE(minX) .OR. .NOT. IEEE_IS_FINITE(maxX)) RETURN
        IF (.NOT. IEEE_IS_FINITE(minY) .OR. .NOT. IEEE_IS_FINITE(maxY)) RETURN
        IF (.NOT. IEEE_IS_FINITE(minZ) .OR. .NOT. IEEE_IS_FINITE(maxZ)) RETURN

        IF (minX == maxX .OR. minY == maxY .OR. minZ == maxZ) THEN
            answer = 0.0_C_DOUBLE
            RETURN
        END IF

        h1 = (maxX - minX) / REAL(n, C_DOUBLE)
        h2 = (maxY - minY) / REAL(n, C_DOUBLE)
        h3 = (maxZ - minZ) / REAL(n, C_DOUBLE)
        IF (.NOT. IEEE_IS_FINITE(h1)) RETURN
        IF (.NOT. IEEE_IS_FINITE(h2)) RETURN
        IF (.NOT. IEEE_IS_FINITE(h3)) RETURN
        total = 0.0_C_DOUBLE
        DO i = 0, INT(n, C_INT64_T)
            point1 = minX + REAL(i, C_DOUBLE) * h1
            IF (i == INT(n, C_INT64_T)) point1 = maxX
            IF (.NOT. IEEE_IS_FINITE(point1)) RETURN
            weight1 = 1.0_C_DOUBLE
            IF (i == 0 .OR. i == INT(n, C_INT64_T)) weight1 = 0.5_C_DOUBLE
            DO j = 0, INT(n, C_INT64_T)
                point2 = minY + REAL(j, C_DOUBLE) * h2
                IF (j == INT(n, C_INT64_T)) point2 = maxY
                IF (.NOT. IEEE_IS_FINITE(point2)) RETURN
                weight2 = 1.0_C_DOUBLE
                IF (j == 0 .OR. j == INT(n, C_INT64_T)) weight2 = 0.5_C_DOUBLE
                DO k = 0, INT(n, C_INT64_T)
                    point3 = minZ + REAL(k, C_DOUBLE) * h3
                    IF (k == INT(n, C_INT64_T)) point3 = maxZ
                    IF (.NOT. IEEE_IS_FINITE(point3)) RETURN
                    weight3 = 1.0_C_DOUBLE
                    IF (k == 0 .OR. k == INT(n, C_INT64_T)) weight3 = 0.5_C_DOUBLE
                    term = ff(point1, point2, point3) * weight1 * weight2 * weight3
                    IF (.NOT. IEEE_IS_FINITE(term)) RETURN
                    total = total + term
                    IF (.NOT. IEEE_IS_FINITE(total)) RETURN
                END DO
            END DO
        END DO

        result = total * h1 * h2 * h3
        IF (IEEE_IS_FINITE(result)) answer = result
    END FUNCTION fortran_triple_integral_func
END MODULE fortran_triple_integral_module