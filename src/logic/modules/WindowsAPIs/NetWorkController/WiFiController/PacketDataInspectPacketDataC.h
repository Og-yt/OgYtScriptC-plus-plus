#ifndef PACKETDATAINSPECTPACKETDATA_H
#define PACKETDATAINSPECTPACKETDATA_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_packet_data_inspect_packet_data_c_sub_func(GOTRASDATA data, GOLENGTH length, GOLINKTYPE linkType, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (data == NULL || length == NULL || linkType == NULL)
    {
        return false;
    }

    HMODULE dll = GoWiFiModuleImport(GOWIFIDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOWIFIREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using PACKETDATAINSPECTPACKETDATA = GOWIFICTRLAPIRESULT(*)(GOTRASDATA, GOLENGTH, GOLINKTYPE);
    PACKETDATAINSPECTPACKETDATA packetDataInspectPacketDataC = reinterpret_cast<PACKETDATAINSPECTPACKETDATA>(GetProcAddress(dll, "PacketDataInspectPacketDataC"));
    if (packetDataInspectPacketDataC == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "PacketDataInspectPacketDataC");
        return false;
    }

    if (packetDataInspectPacketDataC(data, length, linkType) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "PacketDataInspectPacketDataC");
        return false;
    }

    return true;
}

#endif // PACKETDATAINSPECTPACKETDATA_H