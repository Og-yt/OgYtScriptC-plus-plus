#ifndef ARM64POISSONDISTRIBUTIONPMF_H
#define ARM64POISSONDISTRIBUTIONPMF_H

#include <windows.h>

using ARM64PoissonDistributionPMFFunction = double(*)(long long, long long);

struct ARM64PoissonDistributionPMFModule
{
    HMODULE handle = nullptr;
    ARM64PoissonDistributionPMFFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    ARM64PoissonDistributionPMFModule()
    {
        handle = LoadMathModuleDll("__arm64_poisson_distribution_pmf.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<ARM64PoissonDistributionPMFFunction>(GetProcAddress(handle, "__arm64_poisson_distribution_pmf"));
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

#endif // ARM64POISSONDISTRIBUTIONPMF_H