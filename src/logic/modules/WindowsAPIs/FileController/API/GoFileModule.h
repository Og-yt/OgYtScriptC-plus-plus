#ifndef GOFILEMODULE_H
#define GOFILEMODULE_H

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline HMODULE GoFileModuleImport(GOMODULENAME moduleName, LINE line_num, MESSAGE result_text, BUFFER buffer)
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

#endif // GOFILEMODULE_H