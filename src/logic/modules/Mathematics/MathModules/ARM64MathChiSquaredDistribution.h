#ifndef ARM64MATHCHISQUAREDDISTRIBUTION_H
#define ARM64MATHCHISQUAREDDISTRIBUTION_H

#include <windows.h>

using ARM64MathChiSquaredDistributionFunction = double(*)(long long, long long);

struct ARM64MathChiSquaredDistributionModule
{
    HMODULE handle = nullptr;
    ARM64MathChiSquaredDistributionFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    ARM64MathChiSquaredDistributionModule()
    {
        handle = LoadMathModuleDll("__arm64_chi_squared_distribution.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<ARM64MathChiSquaredDistributionFunction>(GetProcAddress(handle, "__arm64_chi_squared_distribution"));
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

#endif // ARM64MATHCHISQUAREDDISTRIBUTION_H