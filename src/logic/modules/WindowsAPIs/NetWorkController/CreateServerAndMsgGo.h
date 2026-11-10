#ifndef CREATESERVERANDMSGGO_H
#define CREATESERVERANDMSGGO_H

#include <windows.h>

#include <type_traits>
#include <memory>

#include "GoNetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_create_server_and_msg_go_sub_func(GOSVCPATH path, GOSVCMSG msg, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (path == NULL || msg == NULL)
    {
        return false;
    }

    static MUTEX dll_mutex;
    static HMODULE registered_dll = NULL;
    LOCK lock(dll_mutex);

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

    using CREATESVCANDMSGGO = GONETAPIRESULT(*)(GOSVCPATH, GOSVCMSG);
    CREATESVCANDMSGGO createSvc = reinterpret_cast<CREATESVCANDMSGGO>(GetProcAddress(dll, "CreateServerAndMsgGo"));
    if (createSvc == NULL)
    {
        return GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "CreateServerAndMsgGo");
    }

    if (createSvc(path, msg) != 0)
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

#endif // CREATESERVERANDMSGGO_H