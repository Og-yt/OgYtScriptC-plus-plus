#ifndef OPENFILE_H
#define OPENFILE_H

#include "GoFileModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_open_file_sub_func(GOFILENAME fileName, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (fileName == NULL)
    {
        return false;
    }

    HMODULE dll = GoFileModuleImport(GOFILEDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOFILEREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using OPENFILE = GOFILEAPIRESULT(*)(GOFILENAME);
    OPENFILE openFile = reinterpret_cast<OPENFILE>(GetProcAddress(dll, "OpenFile"));
    if (openFile == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "OpenFile");
        return false;
    }

    if (openFile(fileName) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "OpenFile");
        return false;
    }

    return true;
}

#endif // OPENFILE_H