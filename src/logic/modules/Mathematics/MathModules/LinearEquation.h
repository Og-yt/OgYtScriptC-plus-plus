#ifndef LINEAREQUATION_H
#define LINEAREQUATION_H

#include <windows.h>

using LinearEquationFunction = double (*)(long long, long long, long long, long long);

struct LinearEquationModule
{
    HMODULE handle = nullptr;
    LinearEquationFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    LinearEquationModule()
    {
        handle = LoadMathModuleDll("__arm64_linear_equation.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<LinearEquationFunction>(GetProcAddress(handle, "__linear_equation"));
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

#endif // LINEAREQUATION_H