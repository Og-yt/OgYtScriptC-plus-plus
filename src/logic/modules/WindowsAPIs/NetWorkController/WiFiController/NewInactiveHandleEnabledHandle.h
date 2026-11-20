#ifndef NEWINACTIVEHANDLEENABLEDHANDLE_H
#define NEWINACTIVEHANDLEENABLEDHANDLE_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_new_inactive_handle_enabled_handle_sub_func(GODEVICECODE deviceCode, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (deviceCode == NULL)
    {
        return false;
    }

    HMODULE dll = GoWiFiModuleImport(GOWIFIDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOWIFIREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using NEWINACTIVEHANDLEENABLEDHANDLE = GOWIFICTRLAPIRESULT(*)(GODEVICECODE);
    NEWINACTIVEHANDLEENABLEDHANDLE newInactiveHandleEnabledHandle = reinterpret_cast<NEWINACTIVEHANDLEENABLEDHANDLE>(GetProcAddress(dll, "NewInactiveHandleEnabledHandle"));
    if (newInactiveHandleEnabledHandle == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "NewInactiveHandleEnabledHandle");
        return false;
    }
    
    if (newInactiveHandleEnabledHandle(deviceCode) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "NewInactiveHandleEnabledHandle");
        return false;
    }

    return true;
}

#endif // NEWINACTIVEHANDLEENABLEDHANDLE_H