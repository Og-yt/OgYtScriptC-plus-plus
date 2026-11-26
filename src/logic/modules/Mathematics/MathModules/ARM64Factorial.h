#ifndef ARM64FACTORIAL_H
#define ARM64FACTORIAL_H

#include <windows.h>

using ARM64FactorialFunction = long long(*)(long long);

struct ARM64FactorialModule
{
    HMODULE handle = nullptr;
    ARM64FactorialFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    ARM64FactorialModule()
    {
        handle = LoadMathModuleDll("__arm64_factorial.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<ARM64FactorialFunction>(GetProcAddress(handle, "__arm64_factorial"));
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

#endif // ARM64FACTORIAL_H