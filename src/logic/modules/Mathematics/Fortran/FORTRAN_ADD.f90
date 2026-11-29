! Fortran module for addition function callable from C
MODULE fortran_add_module
    USE, INTRINSIC :: ISO_C_BINDING
    IMPLICIT NONE

CONTAINS
    ! Subroutine version for C interoperability
    SUBROUTINE fortran_add(a, b, result) BIND(C, NAME="fortran_add")
        REAL(C_FLOAT), INTENT(IN) :: a, b
        REAL(C_FLOAT) :: result

        result = a + b
    END SUBROUTINE fortran_add

    ! Alternative: Function version returning result directly
    FUNCTION fortran_add_func(a, b) BIND(C, NAME="fortran_add_func")
        REAL(C_FLOAT), INTENT(IN) :: a, b
        REAL(C_FLOAT) :: fortran_add_func

        fortran_add_func = a + b
    END FUNCTION fortran_add_func

END MODULE fortran_add_module