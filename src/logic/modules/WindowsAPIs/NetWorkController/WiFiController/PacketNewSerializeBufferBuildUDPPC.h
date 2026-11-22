#ifndef PACKETNEWSERIALIZEBUFFERBUILDUDPPC_H
#define PACKETNEWSERIALIZEBUFFERBUILDUDPPC_H

#include "GoWiFiControlModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_packet_new_serialize_buffer_build_udpp_c_sub_func(GOSRCPORT16 srcPort, GODSTPORT16 dstPort, GOPAYLOAD payLoad, GOPAYLOADLENGTH payLoadLen, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (srcPort == NULL || dstPort == NULL || payLoad == NULL || payLoadLen == NULL)
    {
        return false;
    }

    HMODULE dll = GoWiFiModuleImport(GOWIFIDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOWIFIREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using PACKETNEWSERIALIZEBUFFERBUILDUDPPC = GOWIFICTRLAPIRESULT(*)(GOSRCPORT16, GODSTPORT16, GOPAYLOAD, GOPAYLOADLENGTH);
    PACKETNEWSERIALIZEBUFFERBUILDUDPPC packetNewSerializeBufferBuildUDPPC = reinterpret_cast<PACKETNEWSERIALIZEBUFFERBUILDUDPPC>(GetProcAddress(dll, "PacketNewSerializeBufferBuildUDPPC"));
    if (packetNewSerializeBufferBuildUDPPC == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "PacketNewSerializeBufferBuildUDPPC");
        return false;
    }

    if (packetNewSerializeBufferBuildUDPPC(srcPort, dstPort, payLoad, payLoadLen) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "PacketNewSerializeBufferBuildUDPPC");
        return false;
    }

    return true;
}

#endif // PACKETNEWSERIALIZEBUFFERBUILDUDPPC_H