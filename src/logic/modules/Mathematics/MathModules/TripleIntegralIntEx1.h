#ifndef TRIPLEINTEGRALINTEX1_H
#define TRIPLEINTEGRALINTEX1_H

#include <windows.h>

using TripleIntegralIntEx1Function = double (*)(long long, long long, long long, long long, long long, long long, long long);

struct TripleIntegralIntEx1Module
{
    HMODULE handle = nullptr;
    TripleIntegralIntEx1Function function = nullptr;
    DWORD error = GetLastError();

    TripleIntegralIntEx1Module()
    {
        handle = LoadMathModuleDll("__arm64_triple_integral_int_ex1.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<TripleIntegralIntEx1Function>(GetProcAddress(handle, "__triple_integral_int_ex1"));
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

#endif // TRIPLEINTEGRALINTEX1_H