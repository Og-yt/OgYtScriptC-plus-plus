#ifndef SERVETLS_H
#define SERVETLS_H

#include <windows.h>

#include <memory>

#include "GoNetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_serve_tls_sub_func(GOPORT port, GOROUTE route, GOROOT root, GOFILENAME fileName, GOCERTFILE certFile, GOKEYFILE keyFile, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (port == NULL || route == NULL || root == NULL || fileName == NULL || certFile == NULL || keyFile == NULL)
    {
        return 0;
    }

    HMODULE dll = GoModuleImport(GONETDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return 0;
    }

    std::unique_ptr<REMOVEPOINTER, decltype(&FreeLibrary)> dll_owner(dll, &FreeLibrary);
    using SERVETLS = GONETAPIRESULT(*)(GOPORT, GOROUTE, GOROOT, GOFILENAME, GOCERTFILE, GOKEYFILE);
    SERVETLS serveTLS = reinterpret_cast<SERVETLS>(GetProcAddress(dll, "ServeTLS"));
    if (serveTLS == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "ServeTLS");
        return false;
    }

    if (serveTLS(port, route, root, fileName, certFile, keyFile) != 0)
    {
        // NetWorkError::Go::
        return false;
    }

    return true;
}

#endif // SERVETLS_H