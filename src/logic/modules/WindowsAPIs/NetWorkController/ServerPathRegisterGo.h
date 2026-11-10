#ifndef SERVERPATHREGISTERGO_H
#define SERVERPATHREGISTERGO_H

#include <windows.h>

#include <type_traits>
#include <memory>
#include <mutex>

#include "GoNetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_server_path_register_go_sub_func(GOSVCPATH path, GOSVCMSG msg, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (path == NULL || msg == NULL)
    {
        return false;
    }

    static std::mutex dll_mutex;
    static HMODULE registered_dll = NULL;
    std::lock_guard<std::mutex> lock(dll_mutex);

    std::unique_ptr<REMOVEPOINTER, decltype(&FreeLibrary)> dll_owner(NULL, &FreeLibrary);
    HMODULE dll = registered_dll;
    if (dll == NULL)
    {
        dll = GoModuleImport(GONETDLL, line_num, result_text, buffer);
        if (dll == NULL)
        {
            return false;
        }
        dll_owner.reset(dll);
    }

    using SERVERPATHREGISTERGO = GONETAPIRESULT (*)(GOSVCPATH, GOSVCMSG);
    SERVERPATHREGISTERGO register_path = reinterpret_cast<SERVERPATHREGISTERGO>(GetProcAddress(dll, "ServerPathRegisterGo"));
    if (register_path == NULL)
    {
        return GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "ServerPathRegisterGo");
    }

    if (register_path(path, msg) != 0)
    {
        result_text += ErrorLogic::build_msg(line_num, "Failed to register the Go server path.\n");
        ErrorLogic::highlight_line(buffer, line_num);
        return false;
    }

    if (registered_dll == NULL)
    {
        registered_dll = dll_owner.release();
    }

    return true;
}

#endif // SERVERPATHREGISTERGO_H