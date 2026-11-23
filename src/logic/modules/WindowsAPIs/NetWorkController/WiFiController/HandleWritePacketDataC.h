#ifndef HANDLEWRITEPACKETDATAC_H
#define HANDLEWRITEPACLETDATAC_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_handle_write_packet_data_c_sub_func(GOIFACE iface, GOTRASDATA data, GOLENGTH length, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (iface == NULL || data == NULL || length == NULL || length <= 0)
    {
        return false;
    }

    HMODULE dll = GoWiFiModuleImport(GOWIFIDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOWIFIREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using HANDLEWRITEPACLETDATAC = GOWIFICTRLAPIRESULT(*)(GOIFACE, GOTRASDATA, GOLENGTH);
    HANDLEWRITEPACLETDATAC handleWritePacketDataC = reinterpret_cast<HANDLEWRITEPACLETDATAC>(GetProcAddress(dll, "HandleWritePacketDataC"));
    if (handleWritePacketDataC == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "HandleWritePacketDataC");
        return false;
    }

    if (handleWritePacketDataC(iface, data, length) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "HandleWritePacketDataC");
        return false;
    }

    return true;
}

#endif // HANDLEWRITEPACKETDATAC_H