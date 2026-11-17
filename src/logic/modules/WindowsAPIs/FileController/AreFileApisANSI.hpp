#ifndef AREFILEAPISANSI_HPP
#define AREFILEAPISANSI_HPP

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

inline bool handle_are_file_apis_ansi_sub_func(LINE line_num, MESSAGE result_text, BUFFER buffer)
{
    FILECTRL4 file = AreFileApisANSI();
    if (!file)
    {
        FileError::handle_file_invalid_error(line_num, result_text, buffer, file, "AreFileApisANSI");
        return false;
    }

    result_text += file;
    return true;
}

#endif // AREFILEAPISANSI_HPP