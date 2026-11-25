#ifndef TETRAINTEGRALINTFAST_H
#define TETRAINTEGRALINTFAST_H

#include <windows.h>

using TetraIntegralIntFastFunction = double (*)(long long, long long, long long, long long, long long, long long, long long, long long);

struct TetraIntegralIntFastModule
{
    HMODULE handle = nullptr;
    TetraIntegralIntFastFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    TetraIntegralIntFastModule()
    {
        handle = LoadMathModuleDll("__arm64_tetra_integral_int_fast.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<TetraIntegralIntFastFunction>(GetProcAddress(handle, "__tetra_integral_int_fast"));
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

#endif // TETRAINTEGRALINTFAST_H