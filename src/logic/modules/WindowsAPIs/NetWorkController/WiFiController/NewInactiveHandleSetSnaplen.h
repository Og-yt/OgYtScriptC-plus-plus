#ifndef NEWINACTIVEHANDLESETSNAPLEN_H
#define NEWINACTIVEHANDLESETSNAPLEN_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_new_inactive_handle_set_snaplen_sub_func(GODEVICECODE deviceCode, GOBYTECOUNT byteCount, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (deviceCode == NULL || byteCount == NULL)
    {
        return false;
    }

    HMODULE dll = GoWiFiModuleImport(GOWIFIDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOWIFIREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using NEWINACTIVEHANDLESETSNAPLEN = GOWIFICTRLAPIRESULT(*)(GODEVICECODE, GOBYTECOUNT);
    NEWINACTIVEHANDLESETSNAPLEN newInactiveHandleSetSnapLen = reinterpret_cast<NEWINACTIVEHANDLESETSNAPLEN>(GetProcAddress(dll, "NewInactiveHandleSetSnaplen"));
    if (newInactiveHandleSetSnapLen == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "NewInactiveHandleSetSnaplen");
        return false;
    }

    if (newInactiveHandleSetSnapLen(deviceCode, byteCount) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "NewInactiveHandleSetSnaplen");
        return false;
    }

    return true;
}

#endif // NEWINACTIVEHANDLESETSNAPLEN_H