#ifndef SERVEFILEFS_H
#define SERVEFILEFS_H

#include <windows.h>

#include <memory>

#include "GoNetModule.h"

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_serve_file_fs_sub_func(LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    HMODULE dll = GoModuleImport(GONETDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    // std::unique_ptr<REMOVEPOINTER, decltype(&FreeLibrary)>
}

#endif // SERVEFILEFS_H