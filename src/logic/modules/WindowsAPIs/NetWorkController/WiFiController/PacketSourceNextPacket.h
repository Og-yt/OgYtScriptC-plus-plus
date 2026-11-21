#ifndef PACKETSOURCENEXTPACKET_H
#define PACKETSOURCENEXTPACKET_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_packet_source_next_packet_sub_func(GONAME name, GOCOUNT count1, GOCOUNT count2, GOMAXLENGTH maxLen1, GOMAXLENGTH maxLen2, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (name == NULL || count1 == NULL || count2 == NULL || maxLen1 == NULL || maxLen2 == NULL)
    {
        return false;
    }

    HMODULE dll = GoWiFiModuleImport(GOWIFIDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOWIFIREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using PACKETSOURCENEXTPACKET = GOWIFICTRLAPIRESULT(*)(GONAME, GOCOUNT, GOCOUNT, GOMAXLENGTH, GOMAXLENGTH);
    PACKETSOURCENEXTPACKET packetSourceNextPacket = reinterpret_cast<PACKETSOURCENEXTPACKET>(GetProcAddress(dll, "PacketSourceNextPacket"));
    if (packetSourceNextPacket == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "PacketSourceNextPacket");
        return false;
    }

    if (packetSourceNextPacket(name, count1, count2, maxLen1, maxLen2) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "PacketSourceNextPacket");
        return false;
    }

    return true;
}

#endif // PACKETSOURCENEXTPACKET_H