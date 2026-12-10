#ifndef ARM64MATHDICHOTOMY_H
#define ARM64MATHDICHOTOMY_H

#include <windows.h>

using ARM64MathDichotomyFunction = int(*)(double, double, double);

struct ARM64MathDichotomyModule
{
    HMODULE handle = nullptr;
    ARM64MathDichotomyFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    ARM64MathDichotomyModule()
    {
        handle = LoadMathModuleDll("__arm64_dichotomy.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<ARM64MathDichotomyFunction>(GetProcAddress(handle, "__arm64_dichotomy"));
        if (function == nullptr)
        {
            error = GetLastError();
            if (error == ERROR_SUCCESS)
            {
                error = ERROR_PROC_NOT_FOUND;
            }

            FreeLibrary(handle);
            handle = nullptr;
        }
    }
};

#endif // ARM64MATHDICHOTOMY_H
