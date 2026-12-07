#ifndef ARM64GAMMADISTRIBUTION_H
#define ARM64GAMMADISTRIBUTION_H

#include <windows.h>

using ARM64GammaDistributionFunction = double(*)(long long, long long, long long);

struct ARM64GammaDistributionModule
{
    HMODULE handle = nullptr;
    ARM64GammaDistributionFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    ARM64GammaDistributionModule()
    {
        handle = LoadMathModuleDll("__arm64_gamma_distribution.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<ARM64GammaDistributionFunction>(GetProcAddress(handle, "__arm64_gamma_distribution"));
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

#endif // ARM64GAMMADISTRIBUTION_H