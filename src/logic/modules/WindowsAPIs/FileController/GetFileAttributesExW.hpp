#ifndef GETFILEATTRIBUTESEXW_HPP
#define GETFILEATTRIBUTESEXW_HPP

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_get_file_attributes_ex_w_sub_func(FILEPATH filePath, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    std::ostringstream oss;

    WIN32_FILE_ATTRIBUTE_DATA attrData = {};
    FILECTRL4 file = GetFileAttributesExW(filePath, GetFileExInfoStandard, &attrData);

    if (file != ERROR_SUCCESS)
    {
        FileError::handle_file_invalid_error(line_num, result_text, buffer, file, "GetFileAttributesExW");
        return 0;
    }

    oss << "File Attribute: " << attrData.dwFileAttributes << "\n";
    result_text += oss.str();

    return true;
}

#endif // GETFILEATTRIBUTESEXW_HPP