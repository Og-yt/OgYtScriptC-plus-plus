#ifndef ARM64FDISTRIBUTION_H
#define ARM64FDISTRIBUTION_H

#include <windows.h>

using ARM64FDistributionFunction = double(*)(long long, long long, long long);

struct ARM64FDistributionModule
{
    HMODULE handle = nullptr;
    ARM64FDistributionFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    ARM64FDistributionModule()
    {
        handle = LoadMathModuleDll("__arm64_f_distribution.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<ARM64FDistributionFunction>(GetProcAddress(handle, "__arm64_f_distribution"));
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

#endif // ARM64FDISTRIBUTION_H