#ifndef ARM64QUARTICEQAUTION_H
#define ARM64QUARTICEQAUTION_H

#include <windows.h>

using ARM64QuarticEquationFunction = double(*)(long long, long long, long long, long long, long long);

struct ARM64QuarticEquationModule
{
    HMODULE handle = nullptr;
    ARM64QuarticEquationFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    ARM64QuarticEquationModule()
    {
        handle = LoadMathModuleDll("__arm64_quartic_equation.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<ARM64QuarticEquationFunction>(GetProcAddress(handle, "__arm64_quartic_equation"));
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

#endif // ARM64QUARTICEQAUTION_H