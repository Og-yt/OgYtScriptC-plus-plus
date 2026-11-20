#ifndef NEWINACTIVEHANDLESETIMMEDIATEMODE_H
#define NEWINACTIVEHANDLESETIMMEDIATEMODE_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_new_inactive_handle_set_immediate_mode_sub_func(GODEVICECODE deviceCode, LINE line_num, MESSAGE result_text, BUFFER buffer)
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
    using NEWINACTIVEHANDLESETIMMEDIATEMODE = GOWIFICTRLAPIRESULT(*)(GODEVICECODE);
    NEWINACTIVEHANDLESETIMMEDIATEMODE newInactiveHandleSetImmediateMode = reinterpret_cast<NEWINACTIVEHANDLESETIMMEDIATEMODE>(GetProcAddress(dll, "NewInactiveHandleSetimmediateMode"));
    if (newInactiveHandleSetImmediateMode == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "NewInactiveHandleSetimmediateMode");
        return false;
    }

    if (newInactiveHandleSetImmediateMode(deviceCode) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "NewInactiveHandleSetimmediateMode");
        return false;
    }

    return true;
}

#endif // NEWINACTIVEHANDLESETIMMEDIATEMODE_H