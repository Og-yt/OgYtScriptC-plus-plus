#ifndef FETCHHTTP_H
#define FETCHHTTP_H

#include <windows.h>

#include <memory>

#include "GoNetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_fetch_http_sub_func(const std::string &url,
                                       LINE line_num,
                                       MESSAGE result_text,
                                       BUFFER buffer)
{
    HMODULE dll = GoModuleImport(GONETDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    FETCHHTTPFN fetch = reinterpret_cast<FETCHHTTPFN>(GetProcAddress(dll, "FetchHTTP"));
    if (fetch == NULL)
    {
        return GoModuleError::handle_fetch_http_func_not_found_in_dll_file(line_num, result_text, buffer);
    }

    FREERESPONSEFN free_response =
        reinterpret_cast<FREERESPONSEFN>(GetProcAddress(dll, "FreeNetworkResponse"));
    if (free_response == NULL)
    {
        return GoModuleError::handle_free_network_response_func_not_found_in_dll_file(line_num, result_text, buffer);
    }

    unsigned char *response = NULL;
    size_t response_length = 0;
    int fetch_result = fetch(const_cast<char *>(url.c_str()), &response, &response_length);
    std::unique_ptr<unsigned char, FREERESPONSEFN> response_owner(response, free_response);
    if (fetch_result != 0)
    {
        return NetWorkError::handle_fetch_http_failed(line_num, result_text, buffer);
    }

    if (response_length > 0 && response == NULL)
    {
        return NetWorkError::handle_fetch_http_failed(line_num, result_text, buffer);
    }

    if (response_length > 0)
    {
        result_text.append(reinterpret_cast<const char *>(response), response_length);
    }
    return true;
}

#endif // FETCHHTTP_H