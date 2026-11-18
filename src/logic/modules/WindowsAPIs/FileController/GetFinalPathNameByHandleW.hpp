#ifndef GETFINALPATHNAMEBYHANDLEW_HPP
#define GETFINALPATHNAMEBYHANDLEW_HPP

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_get_final_path_name_by_handle_w_sub_func(FILEPATH filePath, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (filePath == NULL)
    {
        return false;
    }

    HANDLE hFile = CREATEFILEW(filePath);

    if (hFile == INVALID_HANDLE_VALUE)
    {
        FileError::handle_file_invalid_error(line_num, result_text, buffer, GetLastError(), "CreateFileW");
        return false;
    }

    DWORD bufferSize = MAX_PATH;
    std::vector<wchar_t> buf(bufferSize);

    DWORD length = GetFinalPathNameByHandleW(hFile, buf.data(), bufferSize, DEFAULTFILEFLAGS);
    if (length >= bufferSize)
    {
        bufferSize = length + 1;
        buf.resize(bufferSize);

        length = GetFinalPathNameByHandleW(hFile, buf.data(), bufferSize, DEFAULTFILEFLAGS);
    }

    if (length == 0)
    {
        FileError::handle_file_invalid_error(line_num, result_text, buffer, GetLastError(), "GetFinalPathNameByHandleW");
        return false;
    }

    return true;
}

#endif // GETFINALPATHNAMEBYHANDLEW_HPP