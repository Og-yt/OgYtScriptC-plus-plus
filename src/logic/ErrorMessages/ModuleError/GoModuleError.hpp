#ifndef GOMODULEERROR_HPP
#define GOMODULEERROR_HPP

#include "../../ErrorLogic.hpp"

namespace GoModuleError
{
    inline bool handle_failed_error(LINE line_num, MESSAGE result_text, BUFFER buffer, GOFUNCNAME funcName)
    {
        result_text += ErrorLogic::build_msg(line_num, funcName + " failed.\n");
        ErrorLogic::highlight_line(buffer, line_num);

        return false;
    }

    inline bool handle_go_net_module_loading_error(GODLL dllName, DWORD error_code, LINE line_num, MESSAGE result_text, BUFFER buffer)
    {
        result_text += ErrorLogic::build_msg(
            line_num,
            dllName + " loading failed (Windows error " + std::to_string(error_code) + ")");
        ErrorLogic::highlight_line(buffer, line_num);

        return false;
    }

    inline bool handle_start_network_func_not_found_in_dll_file(LINE line_num, MESSAGE result_text, BUFFER buffer)
    {
        result_text += ErrorLogic::build_msg(line_num, "StartNetwork function not found in gonetwork.dll\n");
        ErrorLogic::highlight_line(buffer, line_num);

        return false;
    }

    inline bool handle_failed_to_start_the_go_network_server(LINE line_num, MESSAGE result_text, BUFFER buffer)
    {
        result_text += ErrorLogic::build_msg(line_num, "Failed to start the Go network server.\n");
        ErrorLogic::highlight_line(buffer, line_num);

        return false;
    }

    inline bool handle_stop_network_func_not_found_in_dll_file(LINE line_num, MESSAGE result_text, BUFFER buffer)
    {
        result_text += ErrorLogic::build_msg(line_num, "StopNetwork function not found in gonetwork.dll\n");
        ErrorLogic::highlight_line(buffer, line_num);

        return false;
    }

    inline bool handle_failed_to_stop_the_go_network_server(LINE line_num, MESSAGE result_text, BUFFER buffer)
    {
        result_text += ErrorLogic::build_msg(line_num, "Failed to stop the Go network server.\n");
        ErrorLogic::highlight_line(buffer, line_num);

        return false;
    }

    inline bool handle_fetch_http_func_not_found_in_dll_file(LINE line_num, MESSAGE result_text, BUFFER buffer)
    {
        result_text += ErrorLogic::build_msg(line_num, "FetchHTTP function not found in gonetwork.dll\n");
        ErrorLogic::highlight_line(buffer, line_num);

        return false;
    }

    inline bool handle_free_network_response_func_not_found_in_dll_file(LINE line_num, MESSAGE result_text, BUFFER buffer)
    {
        result_text += ErrorLogic::build_msg(line_num, "FreeNetworkResponse function not found in gonetwork.dll\n");
        ErrorLogic::highlight_line(buffer, line_num);

        return false;
    }

    inline bool handle_function_and_dll_error(LINE line_num, MESSAGE result_text, BUFFER buffer, GOFUNCNAME funcName)
    {
        result_text += ErrorLogic::build_msg(line_num, funcName + "() function not found in gonetwork.dll\n");
        ErrorLogic::highlight_line(buffer, line_num);

        return false;
    }
}

#endif // GOMODULEERROR_HPP