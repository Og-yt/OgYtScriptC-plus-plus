#ifndef ZEROCOPYREADPACKETDATA_H
#define ZEROCOPYREADPACKETDATA_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_zero_copy_read_packet_data_sub_func(GODEVICECODE deviceCode, GOSNAPLEN snaplen, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (deviceCode == NULL || snaplen == NULL)
    {
        return false;
    }

    HMODULE dll = GoWiFiModuleImport(GOWIFIDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOWIFIREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using ZEROCOPYREADPACKETDATA = GOWIFICTRLAPIRESULT(*)(GODEVICECODE, GOSNAPLEN);
    ZEROCOPYREADPACKETDATA zeroCopyReadPacketData = reinterpret_cast<ZEROCOPYREADPACKETDATA>(GetProcAddress(dll, "ZeroCopyReadPacketData"));
    if (zeroCopyReadPacketData == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "ZeroCopyReadPacketData");
        return false;
    }

    if (zeroCopyReadPacketData(deviceCode, snaplen) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "ZeroCopyReadPacketData");
        return false;
    }

    return true;
}

#endif // ZEROCOPYREADPACKETDATA_H