#ifndef GETFILESIZEEX_HPP
#define GETFILESIZEEX_HPP

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_get_file_size_ex_sub_func(FILEPATH filePath, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (filePath == NULL)
    {
        return false;
    }

    std::ostringstream oss;
    HANDLE hFile = CreateFileW(filePath, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
    {
        FileError::handle_file_invalid_error(line_num, result_text, buffer, GetLastError(), "CreateFileW");
        return false;
    }

    LARGE_INTEGER fileSize;
    if (GetFileSizeEx(hFile, &fileSize))
    {
        oss << "File: " << filePath << "\n";
        oss << "Size: " << fileSize.QuadPart << " bytes\n";

        double sizeMB = static_cast<double>(fileSize.QuadPart) / (1024 * 1024);
        oss << "Size: " << sizeMB << " MB\n";
    }
    else
    {
        FileError::handle_file_invalid_error(line_num, result_text, buffer, GetLastError(), "GetFileSizeEx");
    }

    result_text += oss.str();

    CloseHandle(hFile);
    return true;
}

#endif // GETFILESIZEEX_HPP