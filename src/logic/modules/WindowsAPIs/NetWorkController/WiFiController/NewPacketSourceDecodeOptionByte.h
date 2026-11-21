#ifndef NEWPAKCETSOURCEDECODEOPTIONBYTE_H
#define NEWPAKCETSOURCEDECODEOPTIONBYTE_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_new_packet_source_decode_option_byte_sub_func(GOETHERNET ethernet, GOIPV4 ipv4, GOUDP udp, GOMESSAGE message, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (ethernet == NULL || ipv4 == NULL || udp == NULL || message == NULL)
    {
        return false;
    }

    HMODULE dll = GoWiFiModuleImport(GOWIFIDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOWIFIREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using NEWPAKCETSOURCEDECODEOPTIONBYTE = GOWIFICTRLAPIRESULT(*)(GOETHERNET, GOIPV4, GOUDP, GOMESSAGE);
    NEWPAKCETSOURCEDECODEOPTIONBYTE newPacketSourceDecodeOptionByte = reinterpret_cast<NEWPAKCETSOURCEDECODEOPTIONBYTE>(GetProcAddress(dll, "NewPacketSourceDecodeOptionByte"));
    if (newPacketSourceDecodeOptionByte == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "NewPacketSourceDecodeOptionByte");
        return false;
    }

    if (newPacketSourceDecodeOptionByte(ethernet, ipv4, udp, message) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "NewPacketSourceDecodeOptionByte");
        return false;
    }

    return true;
}

#endif // NEWPAKCETSOURCEDECODEOPTIONBYTE_H