#ifndef LISTENSERVE_H
#define LISTENSERVE_H

#include <windows.h>

#include <memory>

#include "GoNetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_listen_serve_sub_func(GOPORT port, GOMESSAGE message, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (port == NULL || message == NULL)
    {
        return false;
    }

    HMODULE dll = GoModuleImport(GONETDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    std::unique_ptr<REMOVEPOINTER, decltype(&FreeLibrary)> dll_owner(dll, &FreeLibrary);
    using LISTENSERVE = GONETAPIRESULT(*)(GOPORT, GOMESSAGE);
    LISTENSERVE listenServe = reinterpret_cast<LISTENSERVE>(GetProcAddress(dll, "ListenServe"));
    if (listenServe == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "ListenServe");
        return false;
    }

    if (listenServe(port, message) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "ListenServe");
        return false;
    }

    return true;
}

#endif // LISTENSERVE_H