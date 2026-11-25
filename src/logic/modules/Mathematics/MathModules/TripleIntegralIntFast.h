#ifndef TRIPLEINTEGRALINTFAST_H
#define TRIPLEINTEGRALINTFAST_H

#include <windows.h>

using TripleIntegralIntFastFunction = double (*)(long long, long long, long long, long long, long long, long long, long long);

struct TripleIntegralIntFastModule
{
    HMODULE handle = nullptr;
    TripleIntegralIntFastFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    TripleIntegralIntFastModule()
    {
        handle = LoadMathModuleDll("__arm64_triple_integral_int_fast.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<TripleIntegralIntFastFunction>(GetProcAddress(handle, "__triple_integral_int_fast"));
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

#endif // TRIPLEINTEGRALINTFAST_H