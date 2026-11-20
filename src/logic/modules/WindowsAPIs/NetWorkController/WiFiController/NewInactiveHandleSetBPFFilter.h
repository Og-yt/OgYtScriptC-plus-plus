#ifndef NEWINACTIVEHANDLESETBPFFILTER_H
#define NEWINACTIVEHANDLESETBPFFILTER_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_new_inactive_handle_set_bpf_filter_sub_func(GODEVICECODE deviceCode, GOEXPR expr, LINE line_num, MESSAGE result_text, BUFFER buffer)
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
    using NEWINACTIVEHANDLESETBPFFILTER = GOWIFICTRLAPIRESULT(*)(GODEVICECODE, GOEXPR);
    NEWINACTIVEHANDLESETBPFFILTER newInactiveHandleSetBPFFilter = reinterpret_cast<NEWINACTIVEHANDLESETBPFFILTER>(GetProcAddress(dll, "NewInactiveHandleSetBPFFilter"));
    if (newInactiveHandleSetBPFFilter == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "NewInactiveHandleSetBPFFilter");
        return false;
    }

    if (newInactiveHandleSetBPFFilter(deviceCode, expr) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "NewInactiveHandleSetBPFFilter");
        return false;
    }

    return true;
}

#endif // NEWINACTIVEHANDLESETBPFFILTER_H