#ifndef NEWTLSSERVER_H
#define NEWTLSSERVER_H

#include <windows.h>

#include <memory>

#include "../GoNetModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_new_tls_server_sub_func(GOMESSAGE message, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (message == NULL)
    {
        return false;
    }

    HMODULE dll = GoModuleImport(GOTESTDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    std::unique_ptr<REMOVEPOINTER, decltype(&FreeLibrary)> dll_owner(dll, &FreeLibrary);
    using NEWTLSSVC = GONETAPIRESULT (*)(GOMESSAGE);
    NEWTLSSVC newTLSSvc = reinterpret_cast<NEWTLSSVC>(GetProcAddress(dll, "NewTLSServer"));
    if (newTLSSvc == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "NewTLSServer");
        return false;
    }

    if (newTLSSvc(message) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "NewTLSServer");
        return false;
    }

    return true;
}

#endif // NEWTLSSERVER_H