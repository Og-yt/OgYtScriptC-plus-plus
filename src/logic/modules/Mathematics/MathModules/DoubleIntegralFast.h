#ifndef DOUBLEINTEGRALFAST_H
#define DOUBLEINTEGRALFAST_H

#include <windows.h>

using DoubleIntegralFastFunction = double (*)(long long, long long, long long, long long, long long);

struct DoubleIntegralFastModule
{
    HMODULE handle = nullptr;
    DoubleIntegralFastFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    DoubleIntegralFastModule()
    {
        handle = LoadMathModuleDll("__arm64_double_integral_int_fast.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<DoubleIntegralFastFunction>(GetProcAddress(handle, "__double_integral_int_fase"));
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

#endif // DOUBLEINTEGRALFAST_H