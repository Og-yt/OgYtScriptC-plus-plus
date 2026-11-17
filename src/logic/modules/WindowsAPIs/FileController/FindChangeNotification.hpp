#ifndef FINDCHANGENOTIFICATION_HPP
#define FINDCHANGENOTIFICATION_HPP

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_find_change_nofinication_sub_func(FILEPATH watchPath, LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    std::ostringstream oss;
    HANDLE hChange = FindFirstChangeNotificationW(watchPath, FALSE, FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME);
    if (hChange == INVALID_HANDLE_VALUE)
    {
        FileError::handle_file_invalid_error(line_num, result_text, buffer, GetLastError(), "FileFirstChangeNotification");
        return 1;
    }

    oss << "Successfully started watching\n";
    
    std::cin.get();
    if (FindCloseChangeNotification(hChange))
    {
        oss << "Change notification handle successfully closed.\n";
    }
    else
    {
        FileError::handle_file_invalid_error(line_num, result_text, buffer, GetLastError(), "FindCloseChangeNotification");
    }

    result_text += oss.str();
    return false;
}

#endif // FINDCHANGENOTIFICATION_HPP