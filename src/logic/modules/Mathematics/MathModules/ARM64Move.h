#ifndef ARM64MOVE_H
#define ARM64MOVE_H

#include <windows.h>

using ARM64MoveFunction = double (*)(long long, long long);

struct ARM64MoveModule
{
    HMODULE handle = nullptr;
    ARM64MoveFunction function = nullptr;
    DWORD error = ERROR_SUCCESS;

    ARM64MoveModule()
    {
        handle = LoadMathModuleDll("__arm64_move.dll");
        if (handle == nullptr)
        {
            error = GetLastError();
            return;
        }

        function = reinterpret_cast<ARM64MoveFunction>(GetProcAddress(handle, "__arm64_move"));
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

#endif // ARM64MOVE_H