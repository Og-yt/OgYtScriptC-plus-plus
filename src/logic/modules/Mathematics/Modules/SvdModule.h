#ifndef SVDMODULE_H
#define SVDMODULE_H

#include <windows.h>

using SvdScalarFunction = double (*)(long long, long long, long long, long long, long long, long long);

struct SvdModule
{
    HMODULE handle = nullptr;
    SvdScalarFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    SvdModule()
    {
        handle = LoadLibraryA("__arm64_svd.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<SvdScalarFunction>(
            GetProcAddress(handle, "__r_svd_scalar"));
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

#endif // SVDMODULE_H