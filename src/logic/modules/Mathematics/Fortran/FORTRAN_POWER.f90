MODULE fortran_power_module
    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_FLOAT
    IMPLICIT NONE
    
CONTAINS
    FUNCTION fortran_power_func(a, b) BIND(C, NAME="fortran_power_func") RESULT(answer)
        REAL(C_FLOAT), INTENT(IN) :: a
        REAL(C_FLOAT), INTENT(IN) :: b
        REAL(C_FLOAT) :: answer

        answer = a ** b
    END FUNCTION fortran_power_func
END MODULE fortran_power_module