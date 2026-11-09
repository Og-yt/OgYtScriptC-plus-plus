#ifndef GONETWORKINTERFACES_H
#define GONETWORKINTERFACES_H

#include <memory>
#include <string>
#include <type_traits>

#include "GoNetModule.h"

inline bool handle_go_network_interface_query_sub_func(const char *function_name,
                                                       const char *failure_message,
                                                       LINE line_num,
                                                       MESSAGE result_text,
                                                       BUFFER buffer)
{
    HMODULE dll = GoModuleImport(GONETDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }
    std::unique_ptr<std::remove_pointer<HMODULE>::type, decltype(&FreeLibrary)> dll_owner(dll, &FreeLibrary);

    using NETWORKINFOFN = int (*)(unsigned char **, size_t *);
    NETWORKINFOFN get_info = reinterpret_cast<NETWORKINFOFN>(GetProcAddress(dll, function_name));
    if (get_info == NULL)
    {
        result_text += ErrorLogic::build_msg(line_num, std::string(function_name) + " function not found in gonetwork.dll\n");
        ErrorLogic::highlight_line(buffer, line_num);
        return false;
    }

    using FREERESPONSEFN = void (*)(unsigned char *);
    FREERESPONSEFN free_response = reinterpret_cast<FREERESPONSEFN>(GetProcAddress(dll, "FreeNetworkResponse"));
    if (free_response == NULL)
    {
        result_text += ErrorLogic::build_msg(line_num, "FreeNetworkResponse function not found in gonetwork.dll\n");
        ErrorLogic::highlight_line(buffer, line_num);
        return false;
    }

    unsigned char *response = NULL;
    size_t response_length = 0;
    const int query_result = get_info(&response, &response_length);
    std::unique_ptr<unsigned char, FREERESPONSEFN> response_owner(response, free_response);

    if (query_result != 0 || (response_length > 0 && response == NULL))
    {
        response_owner.reset();
        result_text += ErrorLogic::build_msg(line_num, failure_message);
        ErrorLogic::highlight_line(buffer, line_num);
        return false;
    }

    if (response_length > 0)
    {
        result_text.append(reinterpret_cast<const char *>(response), response_length);
    }
    response_owner.reset();
    return true;
}

inline bool handle_get_network_interfaces_sub_func(LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    return handle_go_network_interface_query_sub_func(
        "GetNetworkInterfaces",
        "Failed to get network interfaces.\n",
        line_num,
        result_text,
        buffer);
}

inline bool handle_get_wifi_interfaces_sub_func(LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    return handle_go_network_interface_query_sub_func(
        "GetWiFiInterfaces",
        "Failed to get Wi-Fi interfaces.\n",
        line_num,
        result_text,
        buffer);
}

#endif // GONETWORKINTERFACES_H
