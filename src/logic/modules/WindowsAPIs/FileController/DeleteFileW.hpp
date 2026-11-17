#ifndef DELETEFILEW_HPP
#define DELETEFILEW_HPP

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_delete_file_w_sub_func(FILEPATH targetPath, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    if (targetPath == L"C:\\Windows")
    {
        return false;
    }

    std::ostringstream oss;
    FILECTRL4 success = DeleteFileW(targetPath);
    if (!success)
    {
        FileError::handle_file_invalid_error(line_num, result_text, buffer, GetLastError(), "DeleteFileW");
        return false;
    }
    else
    {
        oss << "Successfully " << targetPath << "\n"; 
    }

    result_text += oss.str();
    return true;
}

#endif // DELETEFILEW_HPP