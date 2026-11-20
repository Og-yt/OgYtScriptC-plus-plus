#ifndef NEWINACTIVEHANDLESETTIMEOUT_H
#define NEWINACTIVEHANDLESETTIMEOUT_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_new_inactive_handle_set_timeout_sub_func(GODEVICECODE deviceCode, LINE line_num, MESSAGE result_text, BUFFER buffer)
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
    using NEWINACTIVEHANDLESETTIMEOUT = GOWIFICTRLAPIRESULT(*)(GODEVICECODE);
    NEWINACTIVEHANDLESETTIMEOUT newInactiveHandleSetTimeout = reinterpret_cast<NEWINACTIVEHANDLESETTIMEOUT>(GetProcAddress(dll, "NewInactiveHandleSetTimeout"));
    if (newInactiveHandleSetTimeout == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "NewInactiveHandleSetTimeout");
        return false;
    }

    if (newInactiveHandleSetTimeout(deviceCode) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "NewInactiveHandleSetTimeout");
        return false;
    }

    return true;
}

#endif // NEWINACTIVEHANDLESETTIMEOUT_H