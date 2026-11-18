#ifndef GOWIFICONTROLMODULE_H
#define GOWIFICONTROLMODULE_H

#include <windows.h>

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline HMODULE GoWiFiModuleImport(GOMODULENAME moduleName, LINE line_num, MESSAGE result_text, BUFFER buffer)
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

#endif // GOWIFICONTROLMODULE_H