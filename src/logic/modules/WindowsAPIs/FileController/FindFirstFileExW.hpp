#ifndef FINDFIRSTFILEEXW_HPP
#define FINDFIRSTFILEEXW_HPP

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_find_first_file_ex_w_sub_func(FILEPATH filePath, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    std::ostringstream oss;

    WIN32_FIND_DATAW infoData = {};
    HANDLE hFile = FindFirstFileExW(filePath, FindExInfoBasic, &infoData, FindExSearchNameMatch, NULL, 0);

    DWORD err = GetLastError();
    if (hFile != ERROR_SUCCESS)
    {
        FileError::handle_file_invalid_error(line_num, result_text, buffer, GetLastError(), "FindFirstFileExW");
    }
    else if (hFile == INVALID_HANDLE_VALUE)
    {
        return false;
    }
    
    oss << hFile;
    result_text += oss.str();

    FindClose(hFile);
    return false;
}

#endif // FINDFIRSTFILEEXW_HPP