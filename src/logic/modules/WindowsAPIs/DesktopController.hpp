#ifndef DESKTOPCONTROLLER_HPP
#define DESKTOPCONTROLLER_HPP

#include <string>
#include <regex>

#include "../../ErrorLogic.hpp"
#include "../../ErrorMessages/Messages.hpp"

#include "DesktopController/DesktopControllerConfig.hpp"

namespace DesktopControl
{
    /* auxGetDevCapsW */
    inline bool handle_aux_get_dev_caps_w(const std::string &line,
                                          int line_num,
                                          std::string &result_text,
                                          Glib::RefPtr<Gtk::TextBuffer> buffer,
                                          bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "AuxGetDevCapsW()");
            return false;
        }

        static const std::regex aux_get_dev_caps_w_re("AuxGetDevCapsW\\(\\);");
        std::smatch match;

        if (std::regex_search(line, match, aux_get_dev_caps_w_re))
        {
            try
            {
                return handle_aux_get_dev_caps_w_sub_func(line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                DesktopError::handle_desktop_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                DesktopError::handle_desktop_exception(line_num, result_text, buffer, "AuxGetDevCapsW");
                return false;
            }
        }

        DesktopError::handle_desktop_call_error(line_num, result_text, buffer, "AuxGetDevCapsW");
        return false;
    }

    /* auxGetNumDevs */
    inline bool handle_aux_get_num_devs(const std::string &line,
                                        int line_num,
                                        std::string &result_text,
                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                        bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_windows_imported(line_num, result_text, buffer, is_imported, "AuxGetNumDevs()");
            return false;
        }

        static const std::regex aux_get_num_devs_re("AuxGetNumDevs\\(\\);");
        std::smatch match;

        if (std::regex_search(line, match, aux_get_num_devs_re))
        {
            try
            {
                return handle_aux_get_num_devs_sub_func(line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                DesktopError::handle_desktop_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                DesktopError::handle_desktop_exception(line_num, result_text, buffer, "AuxGetNumDevs");
                return false;
            }
        }

        DesktopError::handle_desktop_call_error(line_num, result_text, buffer, "AuxGetNumDevs");
    }
}

#endif // DESKTOPCONTROLLER_HPP