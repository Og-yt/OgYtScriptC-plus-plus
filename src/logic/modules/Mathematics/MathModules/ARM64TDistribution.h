#ifndef ARM64TDISTRIBUTION_H
#define ARM64TDISTRIBUTION_H

#include <windows.h>

using ARM64TDistributionFunction = double(*)(long long, long long);

struct ARM64TDistributionModule
{
    HMODULE handle = nullptr;
    ARM64TDistributionFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    ARM64TDistributionModule()
    {
        handle = LoadMathModuleDll("__arm64_t_distribution.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<ARM64TDistributionFunction>(GetProcAddress(handle, "__arm64_t_distribution"));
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

#endif // ARM64TDISTRIBUTION_H