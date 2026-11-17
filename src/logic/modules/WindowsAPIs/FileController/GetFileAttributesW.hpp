#ifndef GETFILEATTRIBUTESW_HPP
#define GETFILEATTRIBUTESW_HPP

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_get_file_attributes_w_sub_func(FILEPATH filePath, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    std::ostringstream oss;
    FILECTRL4 attr = GetFileAttributesW(filePath);
    
    switch (attr)
    {
    case FILE_ATTRIBUTE_DIRECTORY:
        oss << "The attributes of this file are: Directory";
        break;
    case FILE_ATTRIBUTE_READONLY:
        oss << "The attributes of this file are: Read only";
        break;
    case FILE_ATTRIBUTE_HIDDEN:
        oss << "The attributes of this file are: Hidden";
        break;
    case FILE_ATTRIBUTE_SYSTEM:
        oss << "The attributes of this file are: System";
        break;
    case FILE_ATTRIBUTE_ARCHIVE:
        oss << "The attributes of this file are: Archive";
        break;
    case FILE_ATTRIBUTE_NORMAL:
        oss << "The attributes of this file are: Normal";
        break;
    default:
        FileError::handle_file_invalid_error(line_num, result_text, buffer, GetLastError(), "GetFileAttributesW");
    }

    result_text += oss.str();
    return true;
}

#endif // GETFILEATTRIBUTESW_HPP