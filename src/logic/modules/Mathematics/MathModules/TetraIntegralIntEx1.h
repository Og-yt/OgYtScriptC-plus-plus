#ifndef TETRAINTEGRALINTEX1_H
#define TETRAINTEGRALINTEX1_H

#include <windows.h>

using TetraIntegralIntEx1Function = double (*)(long long, long long, long long, long long, long long, long long, long long, long long);

struct TetraIntegralIntEx1Module
{
    HMODULE handle = nullptr;
    TetraIntegralIntEx1Function function = nullptr;
    DWORD error = ERROR_SUCCESS;

    TetraIntegralIntEx1Module()
    {
        handle = LoadMathModuleDll("__arm64_tetra_integral_int_ex1.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<TetraIntegralIntEx1Function>(GetProcAddress(handle, "__tetra_integral_int_ex"));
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

#endif // TETRAINTEGRALINTEX1_H