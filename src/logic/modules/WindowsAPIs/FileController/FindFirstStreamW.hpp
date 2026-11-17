#ifndef FINDFIRSTSTREAMW_HPP
#define FINDFIRSTSTREAMW_HPP

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_find_first_stream_w_sub_func(FILEPATH filePath, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    std::ostringstream oss;

    WIN32_FIND_DATAW infoData = {};
    HANDLE hFind = FindFirstStreamW(filePath, FindStreamInfoStandard, &infoData, 0);
    DWORD err = GetLastError();

    if (err != ERROR_SUCCESS)
    {
        FileError::handle_file_invalid_error(line_num, result_text, buffer, err, "FindFirstStreamW");
        return false;
    }
    else if (err == ERROR_HANDLE_EOF || err == ERROR_NOT_FOUND)
    {
        oss << L"No streams found or file does not exist.\n";
    }

    oss << L"Stream: " << &infoData << "\n";
    result_text += oss.str();

    FindClose(hFind);
    return true;
}

#endif // FINDFIRSTSTREAMW_HPP