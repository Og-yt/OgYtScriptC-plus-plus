#ifndef STARTNETWORK_H
#define STARTNETWORK_H

#include <windows.h>

#include "GoNetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_start_net_work_sub_func(LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    HMODULE dll = GoModuleImport(
        "src/logic/modules/WindowsAPIs/NetWorkController/Go/gonetwork.dll",
        line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GONETWORK start = (GONETWORK)GetProcAddress(dll, "StartNetwork");
    if (start == NULL)
    {
        GoModuleError::handle_start_network_func_not_found_in_dll_file(line_num, result_text, buffer);
        return false;
    }

    if (start() != 0)
    {
        GoModuleError::handle_failed_to_start_the_go_network_server(line_num, result_text, buffer);
        return false;
    }

    return true;
}

#endif // STARTNETWORK_H