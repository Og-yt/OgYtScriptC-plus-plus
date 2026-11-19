#ifndef GETWIFIPACKET_H
#define GETWIFIPACKET_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_get_wifi_packet_sub_func(PWIFIPACKET packet, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (packet == nullptr)
    {
        result_text += ErrorLogic::build_msg(line_num, "Wi-Fi packet output pointer is null.\n");
        ErrorLogic::highlight_line(buffer, line_num);
        return false;
    }

    HMODULE dll = GoWiFiModuleImport(GOWIFIDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOWIFIREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using GETWIFIPACKET = GOWIFICTRLAPIRESULT(*)(PWIFIPACKET);
    GETWIFIPACKET getWiFiPacket = reinterpret_cast<GETWIFIPACKET>(GetProcAddress(dll, "GetWiFiPacket"));
    if (getWiFiPacket == NULL)
    {
        result_text += ErrorLogic::build_msg(line_num, "GetWiFiPacket() function not found in WiFiMonitor.dll\n");
        ErrorLogic::highlight_line(buffer, line_num);
        return false;
    }

    const int status = getWiFiPacket(packet);
    if (status < 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "GetWiFiPacket");
        return false;
    }

    if (status == 0)
    {
        result_text += "No Wi-Fi packet available.\n";
        return true;
    }

    const char *protocol =
        packet->protocol == 6 ? "TCP" :
        packet->protocol == 17 ? "UDP" : "Other";
    result_text += std::string(packet->sourceIP) + ":" +
        std::to_string(packet->sourcePort) + " -> " +
        packet->destinationIP + ":" +
        std::to_string(packet->destinationPort) + " [" +
        protocol + ", " + std::to_string(packet->packetSize) +
        " bytes]\n";

    return true;
}

#endif // GETWIFIPACKET_H