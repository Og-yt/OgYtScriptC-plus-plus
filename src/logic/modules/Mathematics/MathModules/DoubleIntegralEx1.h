#ifndef DOUBLEINTEGRALEX1_H
#define DOUBLEINTEGRALEX1_H

#include <windows.h>

using DoubleIntegralEx1Function = double (*)(long long, long long, long long, long long, long long);

struct DoubleIntegralEx1Module
{
    HMODULE handle = nullptr;
    DoubleIntegralEx1Function function = nullptr;
    DWORD error = ERROR_SUCCESS;

    DoubleIntegralEx1Module()
    {
        handle = LoadMathModuleDll("__arm64_double_integral_int_ex1.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<DoubleIntegralEx1Function>(GetProcAddress(handle, "__double_integral_int_ex1"));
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

#endif // DOUBLEINTEGRALEX1_H