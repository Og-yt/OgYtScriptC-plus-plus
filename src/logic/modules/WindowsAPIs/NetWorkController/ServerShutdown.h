#ifndef SERVERSHUTDOWN_H
#define SERVERSHUTDOWN_H

#include "GoNetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_server_shutdown_sub_func(LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    HMODULE dll = GoModuleImport(GONETDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    REMOVEPTR_PTR dll_owner(dll, &FreeLibrary);
    using SVCSHUTDOWN = GONETAPIRESULT(*)();
    SVCSHUTDOWN serverShutdown = reinterpret_cast<SVCSHUTDOWN>(GetProcAddress(dll, "ServerShutdown"));
    if (serverShutdown == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "ServerShutdown");
        return false;
    }

    if (serverShutdown() != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "ServerShutdown");
        return false;
    }

    return true;
}

#endif // SERVERSHUTDOWN_H