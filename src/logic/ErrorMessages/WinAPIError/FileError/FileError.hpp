#ifndef FILEERROR_HPP
#define FILEERROR_HPP

#include "../../../ErrorLogic.hpp"

namespace FileError
{
    inline bool handle_file_invalid_argument(LINE line_num, MESSAGE result_text, BUFFER buffer)
    {
        result_text += ErrorLogic::build_msg(line_num, "Invalid argument.\n");
        ErrorLogic::highlight_line(buffer, line_num);

        return false;
    }

    inline bool handle_file_exception(LINE line_num, MESSAGE result_text, BUFFER buffer, FILEFUNCNAME funcName)
    {
        result_text += ErrorLogic::build_msg(line_num, funcName + "() exception.\n");
        ErrorLogic::highlight_line(buffer, line_num);

        return false;
    }

    inline bool handle_file_invalid_call(LINE line_num, MESSAGE result_text, BUFFER buffer, FILEFUNCNAME funcName)
    {
        result_text += ErrorLogic::build_msg(line_num, "Invalid " + funcName + "() call.\n");
        ErrorLogic::highlight_line(buffer, line_num);

        return false;
    }

    inline bool handle_file_invalid_error(LINE line_num, MESSAGE result_text, BUFFER buffer, FILEERROR err, FILEFUNCNAME funcName)
    {
        result_text += ErrorLogic::build_msg(line_num, funcName + " failed with error: " + std::to_string(err) + "\n");
        ErrorLogic::highlight_line(buffer, line_num);

        return false;
    }
}

#endif // FILEERROR_HPP