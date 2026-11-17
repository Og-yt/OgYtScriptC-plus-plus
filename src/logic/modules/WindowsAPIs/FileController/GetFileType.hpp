#ifndef GETFILETYPE_HPP
#define GETFILETYPE_HPP

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_get_file_type_sub_func(FILEPATH filePath, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    HANDLE hFile = CREATEFILEW(filePath);
    FILECTRL4 result = GetFileType(hFile);

    switch (result)
    {
    case FILE_TYPE_DISK:
        result_text += "File Type: DISK";
        break;
    case FILE_TYPE_CHAR:
        result_text += "File Type: CHAR";
        break;
    case FILE_TYPE_PIPE:
        result_text += "File Type: PIPE";
        break;
    case FILE_TYPE_REMOTE:
        result_text += "File Type: REMOTE";
        break;
    case FILE_TYPE_UNKNOWN:
        result_text += "File Type Unknown";
        break;
    default:
        FileError::handle_file_invalid_error(line_num, result_text, buffer, GetLastError(), "GetFileType");
    }

    return true;
}

#endif // GETFILETYPE_HPP