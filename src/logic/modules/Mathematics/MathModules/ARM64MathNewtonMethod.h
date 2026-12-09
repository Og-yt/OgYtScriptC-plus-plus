#ifndef ARM64MATHNEWTONMETHOD_H
#define ARM64MATHNEWTONMETHOD_H

#include <windows.h>

using ARM64MathNewtonMethodFunction = double(*)(long long, long long, long long);

struct ARM64MathNewtonMethodModule
{
    HMODULE handle = nullptr;
    ARM64MathNewtonMethodFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    ARM64MathNewtonMethodModule()
    {
        handle = LoadMathModuleDll("__arm64_newton_method.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<ARM64MathNewtonMethodFunction>(GetProcAddress(handle, "__arm64_newton_method"));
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

#endif // ARM64MATHNEWTONMETHOD_H