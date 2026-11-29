/*
 * C++ example program to call Fortran DLL function
 * Build from the project root with: make fortran-sample-cpp
 */

#include <iostream>
#include <iomanip>

using namespace std;

/* Function prototypes for Fortran functions */
/* Subroutine version */
extern "C" void fortran_add(float *a, float *b, float *result);

/* Function version */
extern "C" float fortran_add_func(float *a, float *b);

class FortranAddWrapper {
public:
    static float add(float a, float b) {
        float result = 0.0f;
        fortran_add(&a, &b, &result);
        return result;
    }

    static float add_func(float a, float b) {
        return fortran_add_func(&a, &b);
    }
};

int main() {
    cout << "===== Fortran DLL Function Call Example (C++) =====" << endl << endl;

    float a = 15.5f;
    float b = 24.7f;

    cout << fixed << setprecision(2);
    cout << "Method 1: Subroutine version" << endl;
    cout << "Input: a = " << a << ", b = " << b << endl;
    
    float result1 = FortranAddWrapper::add(a, b);
    
    cout << "Result: " << a << " + " << b << " = " << result1 << endl << endl;

    cout << "Method 2: Function version" << endl;
    cout << "Input: a = " << a << ", b = " << b << endl;
    
    float result2 = FortranAddWrapper::add_func(a, b);
    
    cout << "Result: " << a << " + " << b << " = " << result2 << endl << endl;

    cout << "===== Additional Examples =====" << endl;
    
    float test_cases[][2] = {
        {1.0f, 2.0f},
        {5.5f, 4.5f},
        {-3.2f, 7.8f},
        {100.0f, 50.5f},
        {0.1f, 0.2f}
    };

    for (int i = 0; i < 5; i++) {
        float x = test_cases[i][0];
        float y = test_cases[i][1];
        float res = FortranAddWrapper::add(x, y);
        
        cout << x << " + " << y << " = " << res << endl;
    }

    cout << "\nProgram completed successfully!" << endl;
    return 0;
}
