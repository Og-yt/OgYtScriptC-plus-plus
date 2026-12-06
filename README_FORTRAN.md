# Fortran DLL Addition Program - Implementation Complete

## 🎯 Project Overview

This project provides an implementation in which a function that performs addition is written in **Fortran**, compiled as a **Windows DLL**, and made callable from **C/C++**. ## ✨ Key Features

- ✅ Addition implemented in Fortran
- ✅ C-compatible interface using `ISO_C_BINDING`
- ✅ Supports compilation as a DLL (`.dll` format)
- ✅ Directly callable from C
- ✅ Includes a C++ wrapper class
- ✅ Comprehensive test suite
- ✅ Automated build scripts

## 📦 List of Provided Files

### Fortran Source Code
| File | Description |
|---------|------|
| `src/logic/modules/Mathematics/Fortran/FORTRAN_ADD.f90` | Fortran DLL source code (with `ISO_C_BINDING`) |

### C/C++ Interfaces
| File | Description |
|---------|------|
| `fortran_add.h` | C/C++ header file (function prototypes) |
| `src\logic\modules\Mathematics\Fortran\fortran_add_caller.c` | C sample program |
| `src\logic\modules\Mathematics\Fortran\fortran_add_caller_cpp.cpp` | C++ sample program (includes a wrapper class) |

### Build & Test
| File | Description |
|---------|------|
| `src\logic\modules\Mathematics\Fortran\build_fortran_dll.bat` | Windows batch script |
| `src\logic\modules\Mathematics\Fortran\build_fortran_dll.ps1` | PowerShell automated build script |
| `src\logic\modules\Mathematics\Fortran\fortran_add_test.c` | Automated test suite |
| `Makefile` | Includes a target for the Fortran DLL |

### Documentation
| File | Description |
|---------|------|
| `FORTRAN_DLL_BUILD_GUIDE.md` | Detailed build guide |
| | `FORTRAN_DLL_IMPLEMENTATION.md` | Implementation Overview and Usage |
| `README_FORTRAN.md` | This file |

## 🚀 Quick Start

### Step 1: Install Prerequisites

Install a Fortran compiler (choose one of the following):

**MinGW-w64 (Free, Recommended)**
```powershell
# Download from the following URL:
# https://www.mingw-w64.org/

# After installation, verify in PowerShell:
gfortran --version
```

**Intel OneAPI (Paid, High-Performance)**
```powershell
# Download from the following URL:
# https://www.intel.com/developer/tools/oneapi

# After installation, verify in PowerShell:
ifort --version
```

### Step 2: Build the Fortran DLL

**Method A: Using Makefile (Recommended)**
```bash
# Automatic build
make fortran-add

# Run tests
make fortran-test

# Compile sample programs
make fortran-sample-c    # C version
make fortran-sample-cpp  # C++ version

# Build all
make fortran-all
```

**Method B: PowerShell Script**
```powershell
.\src\logic\modules\Mathematics\Fortran\build_fortran_dll.ps1
```

**Method C: Batch Script**
```cmd
.\src\logic\modules\Mathematics\Fortran\build_fortran_dll.bat
```

### Step 3: Run Sample Programs

```bash
# C version
make fortran-sample-c
.\fortran_add_caller.exe

# C++ version
make fortran-sample-cpp
.\fortran_add_caller_cpp.exe
```

## 📚 Usage

### Using with C

```c
#include
``` <stdio.h>
#include "fortran_add.h"

int main() {
float a = 10.5f;
float b = 20.3f;
float result = 0.0f;

// Subroutine version
fortran_add(&a, &b, &result);
printf("Result: %.1f\n", result);  // 30.8

// Function version
float result2 = fortran_add_func(&a, &b);
printf("Result: %.1f\n", result2); // 30.8

return 0;
}
```

**Compilation:**
```bash
gcc -o my_program.exe my_program.c -L./dll -lfortran_add
```

### Usage in C++

```cpp
#include <iostream>
#include "fortran_add.h"

class MathUtils {
public:
static float add(float a, float b) {
float result = 0.0f;
fortran_add(&a, &b, &result);
return result;
}
};

int main() {
float result = MathUtils::add(10.5f, 20.3f);
std::cout << "Result: " << result << std::endl;  // 30.8
return 0;
}
```

**Compilation:**
```bash
g++ -o my_program.exe my_program.cpp -L./dll -lfortran_add
```

## 🔧 Details of the Fortran Source Code

```fortran
! Module: fortran_add_module
! Description: Addition function callable from C

MODULE fortran_add_module
USE, INTRINSIC :: ISO_C_BINDING
IMPLICIT NONE

CONTAINS
! Subroutine version: Returns the result via a pointer 
SUBROUTINE fortran_add(a, b, result) BIND(C, NAME="fortran_add")
REAL(C_FLOAT), INTENT(IN) :: a, b
REAL(C_FLOAT) :: result
result = a + b
END SUBROUTINE fortran_add

! Function version: returns the result as a return value
FUNCTION fortran_add_func(a, b) BIND(C, NAME="fortran_add_func")
REAL(C_FLOAT), INTENT(IN) :: a, b
REAL(C_FLOAT) :: fortran_add_func
fortran_add_func = a + b
END FUNCTION fortran_add_func

END MODULE fortran_add_module
```

**Key Features:**
- `ISO_C_BINDING`: Enables interoperability with the C language.
- `BIND(C, NAME="...")`: Specifies a C-compatible name (no name mangling).
- `REAL(C_FLOAT)`: Corresponds to the C `float` type (32-bit).
- `INTENT(IN)`: Specifies input arguments passed by reference.

## 🧪 Testing

### Running Automated Tests

```bash
make fortran-test
```

Test Cases:
- ✅ Zero + Zero = 0
- ✅ 1 + 2 = 3 (positive integers)
- ✅ -1 + -2 = -3 (negative integers)
- ✅ -1 + 2 = 1 (mixed signs)
- ✅ 3.5 + 2.5 = 6.0 (decimals)
- ✅ 1.5 + (-1.5) = 0 (symmetric negative numbers)
- ✅ 100.5 + 50.25 = 150.75 (larger numbers)

## 📊 Generated Files

After the build, the following files are generated:

```
dll/
├── fortran_add.dll
``` # Main DLL file
└── (libfortran_add.a)   # Static library (for MinGW)
```

## ⚠️ Troubleshooting

### Error: "gfortran/ifort not found"
```powershell
# Please restart PowerShell and try again
# Or verify that the compiler is installed
gfortran --version
ifort --version
```

### Error: "DLL not found"
```powershell
# Add the 'dll' directory to your PATH
$env:PATH += ";$(pwd)\dll"

# Alternatively, copy the file to the current directory
Copy-Item dll\fortran_add.dll .
```

### Error: "undefined reference to `fortran_add'"
```bash
# Check your linking options
# Ensure that -L./dll -lfortran_add is specified

# Verify that the DLL was built correctly
dir dll\fortran_add.dll
```

## 🔗 File Relationship Diagram

```
┌─────────────────────────────────────────────┐
│   FORTRAN_ADD.f90                           │
│   (Fortran source code)                     │
└────────────────┬────────────────────────────┘
                 ↓
┌─────────────────────────────────────────────┐
│   dll/fortran_add.dll                       │
│   (Windows DLL)                             │
└────────────────┬────────────────────────────┘
                 │
        ┌────────┴─────────────┬──────────────┐
        ↓                      ↓              ↓
┌────────────┐      ┌──────────────┐   ┌──────────────┐
│ C Program  │      │ C++ Program  │   │ Test Program │
│ (gcc)      │      │ (g++)        │   │ (gcc)        │
└────────────┘      └──────────────┘   └──────────────┘
```

## 📖 Related Documentation

For detailed information, please refer to the following documents:

1. **FORTRAN_DLL_BUILD_GUIDE.md** - Detailed build instructions
2. **FORTRAN_DLL_IMPLEMENTATION.md** - Implementation details and usage

## 🎓 Learning Resources

### Fortran ISO_C_BINDING
- [GNU Fortran - ISO_C_BINDING](https://gcc.gnu.org/onlinedocs/gfortran/ISO_Binding.html)
- [Intel Fortran Documentation](https://www.intel.com/content/www/en/us/docs/fortran-compiler/)

### MinGW-w64
- [MinGW-w64 Official Site](https://www.mingw-w64.org/)
- [Installation Guide](https://www.mingw-w64.org/online-installer/)

### Windows DLL Programming
- [Microsoft - Create DLLs](https://learn.microsoft.com/en-us/cpp/build/dlls-cpp)
- [Windows DLL Export/Import](https://learn.microsoft.com/en-us/cpp/build/exporting-from-a-dll)

## 💡 Next Steps

Ideas for extending this project:

1. **Adding Mathematical Functions**
- Subtraction, multiplication, and division
- Trigonometric functions (sin, cos, tan)
- Statistical functions (mean, standard deviation, etc.)

2. **Array Operations**
- Element-wise array operations
- Matrix operations

3. **Performance Optimization**
- SIMD optimization
- Parallelization (OpenMP)

4. **Extended Type Support**
- Double precision (`REAL(C_DOUBLE)`)
- Complex numbers (`COMPLEX`)

## ✅ Checklist

Implemented items:

- ✅ Fortran source code (with `ISO_C_BINDING` support)
- ✅ DLL build scripts (PowerShell / Batch)
- ✅ C sample program
- ✅ C++ sample program (wrapper class)
- ✅ Header files
- ✅ Automated test suite
- ✅ Makefile integration
- ✅ Detailed documentation

## 📝 License

This project is provided under the MIT License.

## 🤝 Contributing

Please submit improvement suggestions or bug reports via the project's Issues page.

---

**Last Updated**: 2026-11-29
**Created by**: Copilot SDK in VS Code
**Project**: OgYtScriptC++ / Og-yt