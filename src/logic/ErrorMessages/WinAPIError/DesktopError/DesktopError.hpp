#ifndef DESKTOPERROR_HPP
#define DESKTOPERROR_HPP

#include "../../../ErrorLogic.hpp"
#include "../../../ErrorMessages/Messages.hpp"

namespace DesktopError
{
    inline bool handle_no_auxiliary_audio_device_available(LINE line_num, MESSAGE result_text, BUFFER buffer)
    {
        result_text += "AuxGetDevCapsW(): No auxiliary audio devices available.\n";

        return false;
    }

    inline bool handle_desktop_invalid_error(LINE line_num, MESSAGE result_text, BUFFER buffer, DESKRESULT result, FWINDESK funcName)
    {
        result_text += ErrorLogic::build_msg(line_num, funcName + " failed with error: " + std::to_string(result) + '\n');
        ErrorLogic::highlight_line(buffer, line_num);

        return false;
    }

    inline bool handle_desktop_invalid_argument(LINE line_num, MESSAGE result_text, BUFFER buffer)
    {
        result_text += ErrorLogic::build_msg(line_num, "Invalid argument.\n");
        ErrorLogic::highlight_line(buffer, line_num);

        return false;
    }

    inline bool handle_desktop_exception(LINE line_num, MESSAGE result_text, BUFFER buffer, FWINDESK funcName)
    {
        result_text += ErrorLogic::build_msg(line_num, funcName + "(): exception.\n");
        ErrorLogic::highlight_line(buffer, line_num);

        return false;
    }

    inline bool handle_desktop_call_error(LINE line_num, MESSAGE result_text, BUFFER buffer, FWINDESK funcName)
    {
        result_text += ErrorLogic::build_msg(line_num, "Invalid " + funcName + "() call.\n");
        ErrorLogic::highlight_line(buffer, line_num);

        return false;
    }
}

#endif // DESKTOPERROR_HPP