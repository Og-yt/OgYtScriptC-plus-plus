#ifndef GETFILETIME_HPP
#define GETFILETIME_HPP

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_get_file_time_sub_func(FILEPATH filePath, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    HANDLE hFile = CREATEFILEW(filePath);

    FILECTRL4 file = GetFileTime(hFile, NULL, NULL, NULL);
    if (file != ERROR_SUCCESS)
    {
        FileError::handle_file_invalid_error(line_num, result_text, buffer, GetLastError(), "GetFileTime");
        return false;
    }

    result_text += file;
    return true;
}

#endif // GETFILETIME_HPP