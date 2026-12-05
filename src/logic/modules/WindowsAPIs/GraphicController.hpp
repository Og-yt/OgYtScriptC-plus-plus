#ifndef GRAPHICCONTROLLER_HPP
#define GRAPHICCONTROLLER_HPP

#include <string>
#include <regex>

#include "../../ErrorLogic.hpp"
#include "../../ErrorMessages/Messages.hpp"

namespace GraphicController
{
    /**
     * 
     * @brief ShowPhoto function
     * 
     */
    inline bool handle_show_photo(const std::string &line,
                                                  int line_num,
                                                  std::string &result_text,
                                                  Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                  bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_graphic_imported(line_num, result_text, buffer, is_imported, "ShowPhoto()");
            return false;
        }

        static const std::regex show_photo_re("\\");
        std::smatch match;

        if (std::regex_search(line, match, show_photo_re))
        {
            try
            {
                //
            }
            catch (EX_IA ia)
            {
                //
            }
            catch (EX_E e)
            {
                //
            }
        }

        return false;
    }
}

#endif // GRAPHICCONTROLLER_HPP