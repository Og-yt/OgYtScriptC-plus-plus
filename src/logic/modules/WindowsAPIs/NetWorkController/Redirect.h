#ifndef REDIRECT_H
#define REDIRECT_H

#include <windows.h>

#include <memory>

#include "GoNetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_redirect_sub_func(GOPORT port, GOSVCPATH path, GOSVCMSG target,GOSTATUS status, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (path == NULL || target == NULL)
    {
        result_text += ErrorLogic::build_msg(line_num, "RedirectGo requires a non-null path and target.\n");
        ErrorLogic::highlight_line(buffer, line_num);
        return false;
    }

    HMODULE dll = GoModuleImport(GONETDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    std::unique_ptr<REMOVEPOINTER, decltype(&FreeLibrary)> dll_owner(dll, &FreeLibrary);
    using REDIRECT = GONETAPIRESULT (*)(int, GOSVCPATH, GOSVCMSG, int);
    REDIRECT redirect = reinterpret_cast<REDIRECT>(GetProcAddress(dll, "RedirectGo"));
    if (redirect == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "RedirectGo");
        return false;
    }

    if (redirect(port, path, target, status) != 0)
    {
        result_text += ErrorLogic::build_msg(line_num, "Failed to start the Go redirect server.\n");
        ErrorLogic::highlight_line(buffer, line_num);
        return false;
    }

    return true;
}

#endif // REDIRECT_H