#ifndef OPENFILEAPPEND_H
#define OPENFILEAPPEND_H

#include "GoFileModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_open_file_append_sub_func(GOFILENAME fileName, GOFILECONTENT content, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (fileName == NULL || content == NULL)
    {
        return false;
    }

    HMODULE dll = GoFileModuleImport(GOFILEDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOFILEREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using OPENFILEAPPEND = GOFILEAPIRESULT(*)(GOFILENAME, GOFILECONTENT);
    OPENFILEAPPEND openFileAppend = reinterpret_cast<OPENFILEAPPEND>(GetProcAddress(dll, "OpenFileAppend"));
    if (openFileAppend == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "OpenFileAppend");
        return false;
    }

    if (openFileAppend(fileName, content) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "OpenFileAppend");
        return false;
    }

    return true;
}

#endif // OPENFILEAPPEND_H