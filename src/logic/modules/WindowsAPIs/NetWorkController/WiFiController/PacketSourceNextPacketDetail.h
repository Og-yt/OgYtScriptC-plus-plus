#ifndef PACKETSOURCENEXTPACKETDETAIL_H
#define PACKETSOURCENEXTPACKETDETAIL_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_packet_source_next_packet_detail_sub_func(LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    HMODULE dll = GoWiFiModuleImport(GOWIFIDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOWIFIREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using PACKETSOURCENEXTPACKETDETAIL = GOWIFICTRLAPIRESULT(*)();
    PACKETSOURCENEXTPACKETDETAIL packetSourceNextPacketDetail = reinterpret_cast<PACKETSOURCENEXTPACKETDETAIL>(GetProcAddress(dll, "PacketSourceNextPacketDetail"));
    if (packetSourceNextPacketDetail == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "PacketSourceNextPacketDetail");
        return false;
    }

    if (packetSourceNextPacketDetail() != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "PacketSourceNextPacketDetail");
        return false;
    }

    return true;
}

#endif // PCKETSOURCENEXTPACKETDETAIL_H