#ifndef CREATEDIRECTORY2W_HPP
#define CREATEDIRECTORY2W_HPP

#include <fileapi.h>

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_create_directory_2w_sub_func(FILEPATH filePath, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    std::ostringstream oss;
    if (CreateDirectoryW(filePath, NULL))
    {
        oss << "Successfully created directory: " << filePath << "\n";
    }
    else
    {
        FILEERROR err = GetLastError();

        if (err == ERROR_ALREADY_EXISTS)
        {
            oss << L"Directory already exists: " << filePath << "\n";
        }
        else if (err == ERROR_PATH_NOT_FOUND)
        {
            oss << L"Failed to create directory. The parent path does not exist.\n";
        }
        else
        {
            FileError::handle_file_invalid_error(line_num, result_text, buffer, err, "CreateDirectory2W");
        }
    }

    result_text += oss.str();
    return true;
}

#endif // CREATEDIRECTORY2W_HPP