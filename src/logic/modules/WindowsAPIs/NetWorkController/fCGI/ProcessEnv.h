#ifndef PROCESSENV_H
#define PROCESSENV_H

#include "../GoNetModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_process_env_sub_func(GOKEY key, GOVALUE value, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (key == NULL || value == NULL)
    {
        return false;
    }

    HMODULE dll = GoModuleImport(GOFCGIDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    REMOVEPTR_PTR dll_owner(dll, &FreeLibrary);
    using PROCESSENV = GONETAPIRESULT(*)(GOKEY, GOVALUE);
    PROCESSENV processEnv = reinterpret_cast<PROCESSENV>(GetProcAddress(dll, "ProcessEnv"));
    if (processEnv == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "ProcessEnv");
        return false;
    }

    if (processEnv(key, value) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "ProcessEnv");
        return false;
    }

    return true;
}

#endif // PROCESSENV_H