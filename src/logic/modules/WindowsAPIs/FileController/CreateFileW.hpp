#ifndef CREATEFILEW_HPP
#define CREATEFILEW_HPP

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_create_file_w_sub_func(FILEPATH targetPath, MESSAGE text, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    std::ostringstream oss;

    HANDLE hFile = CreateFileW(targetPath, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
    {
        oss << L"Failed to create file. Error code: " << std::to_string(GetLastError()) << "\n";
        return false;
    }

    DWORD bytesWritten = 0;

    BOOL success = WriteFile(hFile, text.c_str(), (DWORD)text.size(), &bytesWritten, NULL);
    if (!success)
    {
        FileError::handle_file_invalid_error(line_num, result_text, buffer, GetLastError(), "CreateFileW");
    }
    else
    {
        oss << "Successfully wrote " << bytesWritten << " bytes to: " << targetPath << "\n";
    }

    CloseHandle(hFile);
    result_text += oss.str();

    return true;
}

#endif // CREATEFILEW_HPP