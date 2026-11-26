#ifndef ARM64PHI_H
#define ARM64PHI_H

#include <windows.h>

using ARM64PhiFunction = long long (*)(long long);

struct ARM64PhiModule
{
    HMODULE handle = nullptr;
    ARM64PhiFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    ARM64PhiModule()
    {
        handle = LoadMathModuleDll("__arm64_phi.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<ARM64PhiFunction>(GetProcAddress(handle, "__arm64_phi"));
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

#endif // ARM64PHI_H