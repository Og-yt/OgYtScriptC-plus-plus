#ifndef ARM64BETADISTRIBUTION_H
#define ARM64BETADISTRIBUTION_H

#include <windows.h>

using ARM64BetaDistributionFunction = double(*)(long long, long long, long long);

struct ARM64BetaDistributionModule
{
    HMODULE handle = nullptr;
    ARM64BetaDistributionFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    ARM64BetaDistributionModule()
    {
        handle = LoadMathModuleDll("__arm64_beta_distribution.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<ARM64BetaDistributionFunction>(GetProcAddress(handle, "__arm64_beta_distribution"));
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

#endif // ARM64BETADISTRIBUTION_H