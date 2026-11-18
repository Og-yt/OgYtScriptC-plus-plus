#ifndef GETFULLPATHNAMEW_HPP
#define GETFULLPATHNAMEW_HPP

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_get_full_path_name_w_sub_func(FILEPATH filePath, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (filePath == NULL)
    {
        return false;
    }

    HANDLE hFile = CREATEFILEW(filePath);

    DWORD bufferSize = 260;
    std::vector<wchar_t> buf(bufferSize);

    DWORD length = GetFinalPathNameByHandleW(hFile, buf.data(), bufferSize, DEFAULTFILEFLAGS);

    FILECTRL4 fileLength = GetFullPathNameW(filePath, length, buf.data(), NULL);
    if (fileLength == 0 || fileLength >= bufferSize)
    {
        FileError::handle_file_invalid_error(line_num, result_text, buffer, GetLastError(), "GetFullPathNameW");
        return false;
    }

    return true;
}

#endif // GETFULLPATHNAMEW_HPP