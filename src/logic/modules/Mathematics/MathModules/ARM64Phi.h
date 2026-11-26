#ifndef ARM64Phi_H
#define ARM64Phi_H

#include <windows.h>

using ARM64PhiFunction = long long(*)(long long);

struct ARM64PhiModule
{
    HMODULE handle = nullptr;
    ARM64PhiFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    ARM64PhiModule()
    {
        handle = LoadMathModuleDll("__arm64_Phi.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<ARM64PhiFunction>(GetProcAddress(handle, "__arm64_Phi"));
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

#endif // ARM64Phi_H