#ifndef NEWINACTIVEHANDLENEWPACKETSOURCE_H
#define NEWINACTIVEHANDLENEWPACKETSOURCE_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_new_inactive_handle_new_packet_source_sub_func(GODEVICECODE deviceCode, GOEXPR expr, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (deviceCode == NULL || expr == NULL)
    {
        return false;
    }

    HMODULE dll = GoWiFiModuleImport(GOWIFIDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOWIFIREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using NEWINACTIVEHANDLENEWPACKETSOURCE = GOWIFICTRLAPIRESULT(*)(GODEVICECODE, GOEXPR);
    NEWINACTIVEHANDLENEWPACKETSOURCE newInactiveHandleNewPacketSource = reinterpret_cast<NEWINACTIVEHANDLENEWPACKETSOURCE>(GetProcAddress(dll, "NewInactiveHandleNewPacketSource"));
    if (newInactiveHandleNewPacketSource == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "NewInactiveHandleNewPacketSource");
        return false;
    }

    if (newInactiveHandleNewPacketSource(deviceCode, expr) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "NewInactiveHandleNewPacketSource");
        return false;
    }

    return true;
}

#endif // NEWINACTIVEHANDLENEWPACKETSOURCE_H