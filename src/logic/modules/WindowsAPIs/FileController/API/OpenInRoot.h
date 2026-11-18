#ifndef OPENINROOT_H
#define OPENINROOT_H

#include "GoFileModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_open_in_root_sub_func(GOROOTPATH rootPath, GOFILENAME fileName, GOFILECONTENT content, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (rootPath == NULL || fileName == NULL || content == NULL)
    {
        return false;
    }

    HMODULE dll = GoFileModuleImport(GOFILEDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    GOFILEREMOVEPOINTER dll_owner(dll, &FreeLibrary);
    using OPENINROOT = GOFILEAPIRESULT(*)(GOROOTPATH, GOFILENAME, GOFILECONTENT);
    OPENINROOT openInRoot = reinterpret_cast<OPENINROOT>(GetProcAddress(dll, "OpenInRoot"));
    if (openInRoot == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "OpenInRoot");
        return false;
    }

    if (openInRoot(rootPath, fileName, content) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "OpenInRoot");
        return false;
    }

    return true;
}

#endif // OPENINROOT_H