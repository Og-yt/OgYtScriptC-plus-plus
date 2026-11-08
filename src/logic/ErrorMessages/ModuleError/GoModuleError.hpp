#ifndef GOMODULEERROR_HPP
#define GOMODULEERROR_HPP

#include "../../ErrorLogic.hpp"

namespace GoModuleError
{
    inline bool handle_go_net_module_loading_error(GODLL dllName, LINE line_num, MESSAGE result_text, BUFFER buffer)
    {
        result_text += ErrorLogic::build_msg(line_num, dllName + ".dll Loading error.\n");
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
}

#endif // GOMODULEERROR_HPP