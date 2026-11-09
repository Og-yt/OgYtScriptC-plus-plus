#ifndef GETREQUEST_H
#define GETREQUEST_H

#include <windows.h>

#include "GoNetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

#include <string>

inline bool handle_get_request_sub_func(const std::string &request_url,
                                        LINE line_num,
                                        MESSAGE result_text,
                                        BUFFER buffer)
{
    HMODULE dll = GoModuleImport(GONETDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GETREQUESTFN get_request = reinterpret_cast<GETREQUESTFN>(GetProcAddress(dll, "GetRequest"));
    if (get_request == NULL)
    {
        result_text += ErrorLogic::build_msg(line_num, "GetRequest function not found in gonetwork.dll\n");
        ErrorLogic::highlight_line(buffer, line_num);
        return false;
    }

    std::string url = request_url;
    if (get_request(url.data()) != 0)
    {
        result_text += ErrorLogic::build_msg(line_num, "GetRequest failed to fetch the URL.\n");
        ErrorLogic::highlight_line(buffer, line_num);
        return false;
    }

    return true;
}

#endif // GETREQUEST_H