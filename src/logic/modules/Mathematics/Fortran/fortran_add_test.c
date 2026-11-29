/*
 * fortran_add_test.c
 * 
 * Integration test for Fortran DLL functions
 * Tests both subroutine and function versions with various inputs
 */

#include <stdio.h>
#include <math.h>
#include "fortran_add.h"

#define EPSILON 1e-5

typedef struct {
    float a;
    float b;
    float expected;
    const char *description;
} TestCase;

int test_subroutine_version() {
    printf("\n=== Testing Subroutine Version ===\n");
    
    TestCase tests[] = {
        {0.0f, 0.0f, 0.0f, "Zero + Zero"},
        {1.0f, 2.0f, 3.0f, "Positive integers"},
        {-1.0f, -2.0f, -3.0f, "Negative integers"},
        {-1.0f, 2.0f, 1.0f, "Mixed signs"},
        {3.5f, 2.5f, 6.0f, "Decimal numbers"},
        {1.5f, -1.5f, 0.0f, "Opposite decimals"},
        {100.5f, 50.25f, 150.75f, "Large numbers"},
    };

    int num_tests = sizeof(tests) / sizeof(tests[0]);
    int passed = 0;

    for (int i = 0; i < num_tests; i++) {
        float result = 0.0f;
        fortran_add(&tests[i].a, &tests[i].b, &result);
        
        float diff = fabs(result - tests[i].expected);
        int success = diff < EPSILON;
        passed += success;

        printf("Test %d: %s\n", i + 1, tests[i].description);
        printf("  Input: %.2f + %.2f\n", tests[i].a, tests[i].b);
        printf("  Expected: %.2f, Got: %.2f\n", tests[i].expected, result);
        printf("  Status: %s\n", success ? "PASS" : "FAIL");
        printf("\n");
    }

    printf("Subroutine Version: %d/%d tests passed\n", passed, num_tests);
    return passed == num_tests ? 0 : 1;
}

int test_function_version() {
    printf("\n=== Testing Function Version ===\n");
    
    TestCase tests[] = {
        {0.0f, 0.0f, 0.0f, "Zero + Zero"},
        {1.0f, 2.0f, 3.0f, "Positive integers"},
        {-1.0f, -2.0f, -3.0f, "Negative integers"},
        {-1.0f, 2.0f, 1.0f, "Mixed signs"},
        {3.5f, 2.5f, 6.0f, "Decimal numbers"},
        {1.5f, -1.5f, 0.0f, "Opposite decimals"},
        {100.5f, 50.25f, 150.75f, "Large numbers"},
    };

    int num_tests = sizeof(tests) / sizeof(tests[0]);
    int passed = 0;

    for (int i = 0; i < num_tests; i++) {
        float result = fortran_add_func(&tests[i].a, &tests[i].b);
        
        float diff = fabs(result - tests[i].expected);
        int success = diff < EPSILON;
        passed += success;

        printf("Test %d: %s\n", i + 1, tests[i].description);
        printf("  Input: %.2f + %.2f\n", tests[i].a, tests[i].b);
        printf("  Expected: %.2f, Got: %.2f\n", tests[i].expected, result);
        printf("  Status: %s\n", success ? "PASS" : "FAIL");
        printf("\n");
    }

    printf("Function Version: %d/%d tests passed\n", passed, num_tests);
    return passed == num_tests ? 0 : 1;
}

int main() {
    printf("====================================\n");
    printf("Fortran DLL Integration Test Suite\n");
    printf("====================================\n");

    int result1 = test_subroutine_version();
    int result2 = test_function_version();

    printf("\n====================================\n");
    if (result1 == 0 && result2 == 0) {
        printf("All tests PASSED!\n");
        return 0;
    } else {
        printf("Some tests FAILED!\n");
        return 1;
    }
}
