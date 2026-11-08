#ifndef GOSTOPNETWORK_H
#define GOSTOPNETWORK_H

#include <windows.h>

#include "GoNetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_stop_net_work_sub_func(LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    HMODULE dll = GoModuleImport(GONETDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GONETWORK stop = (GONETWORK)GetProcAddress(dll, "StopNetwork");
    if (stop == NULL)
    {
        GoModuleError::handle_stop_network_func_not_found_in_dll_file(line_num, result_text, buffer);
        return false;
    }

    if (stop() != 0)
    {
        GoModuleError::handle_failed_to_stop_the_go_network_server(line_num, result_text, buffer);
        return false;
    }

    return true;
}

#endif // GOSTOPNETWORK_H