#ifndef GONETMODULE_H
#define GONETMODULE_H

#include "Go/gonetwork.h"

#include <windows.h>

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline HMODULE GoModuleImport(GOMODULENAME moduleName, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    HMODULE dll = LoadLibraryA(moduleName);
    if (dll == NULL)
    {
        DWORD error_code = GetLastError();
        GoModuleError::handle_go_net_module_loading_error(moduleName, error_code, line_num, result_text, buffer);
        return NULL;
    }

    return dll;
}

#endif // GONETMODULE_H