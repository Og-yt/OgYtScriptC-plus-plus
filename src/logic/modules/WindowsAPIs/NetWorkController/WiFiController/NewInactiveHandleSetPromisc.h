#ifndef NEWINACTIVEHANDLESETPROMISC_H
#define NEWINACTIVEHANDLESETPROMISC_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_new_inactive_handle_set_promisc_sub_func(GODEVICECODE deviceCode, LINE line_num, MESSAGE result_text, BUFFER buffer)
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
    using NEWINACTIVEHANDLESETPROMISC = GOWIFICTRLAPIRESULT(*)(GODEVICECODE);
    NEWINACTIVEHANDLESETPROMISC newInactiveHandleSetPromisc = reinterpret_cast<NEWINACTIVEHANDLESETPROMISC>(GetProcAddress(dll, "NewInactiveHandleSetPromisc"));
    if (newInactiveHandleSetPromisc == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "NewInactiveHandleSetPromisc");
        return false;
    }

    if (newInactiveHandleSetPromisc(deviceCode) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "NewInactiveHandleSetPromisc");
        return false;
    }

    return true;
}

#endif // NEWINACTIVEHANDLESETPROMISC_H