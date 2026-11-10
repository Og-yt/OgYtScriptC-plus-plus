#ifndef CREATESERVERGO_H
#define CREATESERVERGO_H

#include <windows.h>

#include <type_traits>
#include <memory>

#include "GoNetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_create_server_go_sub_func(GOPORTNUM port, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (port == NULL)
    {
        return false;
    }

    HMODULE dll = GoModuleImport(GONETDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }
    std::unique_ptr<REMOVEPOINTER, decltype(&FreeLibrary)> dll_owner(dll, &FreeLibrary);

    using CREATESVCGO = GONETAPIRESULT(*)(GOPORTNUM);
    CREATESVCGO create_svc_go = reinterpret_cast<CREATESVCGO>(GetProcAddress(dll, "CreateServerGo"));
    if (create_svc_go == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "CreateServerGo");
        return false;
    }

    return true;
}

#endif // CREATESERVERGO_H