#ifndef ARM64NORMALDISTRIBUTIONPDF_H
#define ARM64NORMALDISTRIBUTIONPDF_H

#include <windows.h>

using ARM64NormalDistributionPDFFunction = double(*)(long long, long long, long long);

struct ARM64NormalDistributionPDFModule
{
    HMODULE handle = nullptr;
    ARM64NormalDistributionPDFFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    ARM64NormalDistributionPDFModule()
    {
        handle = LoadMathModuleDll("__arm64_normal_distribution_pdf.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<ARM64NormalDistributionPDFFunction>(GetProcAddress(handle, "__arm64_normal_distribution_pdf"));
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

#endif // ARM64NORMALDISTRIBUTIONPDF_H