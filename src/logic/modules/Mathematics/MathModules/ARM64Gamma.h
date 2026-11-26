#ifndef ARM64GAMMA_H
#define ARM64GAMMA_H

#include <windows.h>

using ARM64GammaFunction = long long(*)(long double);

struct ARM64GammaModule
{
    HMODULE handle = nullptr;
    ARM64GammaFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    ARM64GammaModule()
    {
        handle = LoadMathModuleDll("__arm64_gamma.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<ARM64GammaFunction>(GetProcAddress(handle, "__arm64_gamma"));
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

#endif // ARM64AGMMA_H