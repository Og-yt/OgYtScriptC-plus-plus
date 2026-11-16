#ifndef NEWCHUNKEDWRITER_H
#define NEWCHUNKEDWRITER_H

#include "../GoNetModule.h"

#include "../../../../ErrorLogic.hpp"
#include "../../../../ErrorMessages/Messages.hpp"

inline bool handle_new_chunked_writer_sub_func(GOMESSAGE message, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (message == NULL)
    {
        return false;
    }

    HMODULE dll = GoModuleImport(GOHTTPUTILITYDLL, line_num, result_text, buffer);
    if (dll == NULL)
    {
        return false;
    }

    REMOVEPTR_PTR dll_owner(dll, &FreeLibrary);
    using NEWCHUNKEDWRITER = GONETAPIRESULT(*)(GOMESSAGE);
    NEWCHUNKEDWRITER newChunkedWriter = reinterpret_cast<NEWCHUNKEDWRITER>(GetProcAddress(dll, "NewChunkedWriter"));
    if (newChunkedWriter == NULL)
    {
        GoModuleError::handle_function_and_dll_error(line_num, result_text, buffer, "NewChunkedWriter");
        return false;
    }

    if (newChunkedWriter(message) != 0)
    {
        GoModuleError::handle_failed_error(line_num, result_text, buffer, "NewChunkedWriter");
        return false;
    }

    return true;
}

#endif // NEWCHUNKEDWRITER_H