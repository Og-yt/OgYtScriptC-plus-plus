#ifndef ARM64CORRELATIONCOEFFICIENT_H
#define ARM64CORRELATIONCOEFFICIENT_H

#include <windows.h>

using ARM64CorrelationCoefficientFunction = double (*)(long long, long long, long long);

struct ARM64CorrelationCoefficientModule
{
    HMODULE handle = nullptr;
    ARM64CorrelationCoefficientFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    ARM64CorrelationCoefficientModule()
    {
        handle = LoadMathModuleDll("__arm64_correlation_coefficient.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<ARM64CorrelationCoefficientFunction>(GetProcAddress(handle, "__arm64_correlation_coefficient"));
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

#endif // ARM64CORRELATIONCOEFFICIENT_H