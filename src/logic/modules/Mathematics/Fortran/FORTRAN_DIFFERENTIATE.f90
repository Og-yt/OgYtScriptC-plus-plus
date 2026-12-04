MODULE fortran_differentiate_module
    USE, INTRINSIC :: ISO_C_BINDING, ONLY: C_DOUBLE, C_FUNPTR, C_F_PROCPOINTER
    IMPLICIT NONE

CONTAINS
    FUNCTION fortran_differentiate_func(func, x, h, x1, x2) &
        BIND(C, NAME="fortran_differentiate_func") RESULT(answer)

        ABSTRACT INTERFACE 
            FUNCTION CALLBACK(a, b, c) RESULT(r) BIND(C)
                IMPORT :: C_DOUBLE
                
                REAL(C_DOUBLE), VALUE :: a, b, c
                REAL(C_DOUBLE) :: r

            END FUNCTION CALLBACK
        END INTERFACE

        TYPE(C_FUNPTR), VALUE :: func
        PROCEDURE(CALLBACK), POINTER :: f

        REAL(C_DOUBLE), VALUE :: x, h, x1, x2
        REAL(C_DOUBLE) :: answer

        CALL C_F_PROCPOINTER(func, f)

        answer = (f(x + h, x1, x2) - &
                        f(x - h, x1, x2)) / &
                        (2.0_C_DOUBLE * h)

    END FUNCTION fortran_differentiate_func
END MODULE fortran_differentiate_module