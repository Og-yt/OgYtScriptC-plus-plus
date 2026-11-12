#ifndef SERVEFILEFS_H
#define SERVEFILEFS_H

#include <windows.h>

#include <memory>

#include "GoNetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_serve_file_fs_sub_func(GOPORT port, GOROUTE route, GOROOT root, GOFILENAME fileName, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    HMODULE dll = GoModuleImport(GONETDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    std::unique_ptr<REMOVEPOINTER, decltype(&FreeLibrary)> dll_owner(dll, &FreeLibrary);
    using SERVEFILEFS = GONETAPIRESULT(*)(GOPORT, GOROUTE, GOROOT, GOFILENAME);
    SERVEFILEFS serveFileFs = reinterpret_cast<SERVEFILEFS>(GetProcAddress(dll, "ServeFileFS"));
    if (serveFileFs == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "ServeFileFS");
        return false;
    }

    if (serveFileFs(port, route, root, fileName) != 0)
    {
        NetWorkError::Go::handle_serve_file_fs_invalid_error(line_num, result_text, buffer);
        return false;
    }
}

#endif // SERVEFILEFS_H