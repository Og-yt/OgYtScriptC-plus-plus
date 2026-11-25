#ifndef PENTAINTEGRALINTEX1_H
#define PENTAINTEGRALINTEX1_H

#include <windows.h>

using PentaIntegralIntEx1Function = double (*)(
    long long, long long, long long, long long, long long, long long,
    long long, long long, long long, long long, long long);

struct PentaIntegralIntEx1Module
{
    HMODULE handle = nullptr;
    PentaIntegralIntEx1Function function = nullptr;
    DWORD error = ERROR_SUCCESS;

    PentaIntegralIntEx1Module()
    {
        handle = LoadMathModuleDll("__arm64_penta_integral_int_ex1.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<PentaIntegralIntEx1Function>(GetProcAddress(handle, "__penta_integral_int_ex"));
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

#endif // PENTAINTEGRALINTEX1_H