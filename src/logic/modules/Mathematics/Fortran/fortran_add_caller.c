/*
 * C example program to call Fortran DLL function
 * Build from the project root with: make fortran-sample-c
 */

#include <stdio.h>
#include <windows.h>

/* Function prototypes for Fortran functions */
/* Subroutine version */
extern void fortran_add(float *a, float *b, float *result);

/* Function version */
extern float fortran_add_func(float *a, float *b);

int main() {
    printf("===== Fortran DLL Function Call Example =====\n\n");

    float a = 10.5f;
    float b = 20.3f;
    float result1 = 0.0f;

    printf("Method 1: Subroutine version\n");
    printf("Input: a = %.1f, b = %.1f\n", a, b);
    
    /* Call Fortran subroutine */
    fortran_add(&a, &b, &result1);
    
    printf("Result: %.1f + %.1f = %.1f\n\n", a, b, result1);

    printf("Method 2: Function version\n");
    printf("Input: a = %.1f, b = %.1f\n", a, b);
    
    /* Call Fortran function - note: pass by pointer for compatibility */
    float result2 = fortran_add_func(&a, &b);
    
    printf("Result: %.1f + %.1f = %.1f\n\n", a, b, result2);

    /* Additional examples */
    printf("===== Additional Examples =====\n");
    
    float test_cases[][2] = {
        {1.0f, 2.0f},
        {5.5f, 4.5f},
        {-3.2f, 7.8f},
        {100.0f, 50.5f}
    };

    for (int i = 0; i < 4; i++) {
        float x = test_cases[i][0];
        float y = test_cases[i][1];
        float res = 0.0f;
        
        fortran_add(&x, &y, &res);
        printf("%.1f + %.1f = %.1f\n", x, y, res);
    }

    printf("\nProgram completed successfully!\n");
    return 0;
}
