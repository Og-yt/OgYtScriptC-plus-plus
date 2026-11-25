#ifndef INTEGRALMODULE_H
#define INTEGRALMODULE_H

#include <windows.h>

using IntegralScalarFunction = double (*)(long long, long long, long long);

struct IntegralModule
{
    HMODULE handle = nullptr;
    IntegralScalarFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    IntegralModule()
    {
        handle = LoadMathModuleDll("__arm64_integral_int.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<IntegralScalarFunction>(GetProcAddress(handle, "__integral_int"));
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

#endif // INTEGRALMODULE_H