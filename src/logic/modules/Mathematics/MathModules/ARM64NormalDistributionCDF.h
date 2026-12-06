#ifndef ARM64NORMALDISTRIBUTIONCDF_H
#define ARM64NORMALDISTRIBUTIONCDF_H

#include <windows.h>

using ARM64NormalDistributionCDFFunction = double(*)(long long, long long, long long);

struct ARM64NormalDistributionCDFModule
{
    HMODULE handle = nullptr;
    ARM64NormalDistributionCDFFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    ARM64NormalDistributionCDFModule()
    {
        handle = LoadMathModuleDll("__arm64_normal_distribution_cdf.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<ARM64NormalDistributionCDFFunction>(GetProcAddress(handle, "__arm64_normal_distribution_cdf"));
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

#endif // ARM64NORMALDISTRIBUTIONCDF_H