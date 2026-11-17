#ifndef FILECONTROLS_HPP
#define FILECONTROLS_HPP

#include <string>
#include <regex>

#include "../../ErrorLogic.hpp"
#include "../../ErrorMessages/Messages.hpp"

#include "FileController/FileControllerConfig.hpp"

#include "LPCWSTRToString.hpp"

namespace FileControl
{
    /* AreFileApisANSI */
    inline bool handle_are_file_apis_ansi(const std::string &line,
                                          int line_num,
                                          std::string &result_text,
                                          Glib::RefPtr<Gtk::TextBuffer> buffer,
                                          bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "AreFileApisANSI()");
            return false;
        }

        static const std::regex are_file_apis_ansi_re("AreFileApisANSI\\(\\);");
        std::smatch match;

        if (std::regex_search(line, match, are_file_apis_ansi_re))
        {
            try
            {
                return handle_are_file_apis_ansi_sub_func(line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                FileError::handle_file_exception(line_num, result_text, buffer, "AreFileApisANSI");
                return false;
            }
        }

        FileError::handle_file_invalid_call(line_num, result_text, buffer, "AreFileApisANSI");
        return false;
    }

    /* CompareFileTime */
    inline bool handle_compare_file_time(const std::string &line,
                                         int line_num,
                                         std::string &result_text,
                                         Glib::RefPtr<Gtk::TextBuffer> buffer,
                                         bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "CompareFileTime()");
            return false;
        }

        static const std::regex compare_file_time_re("CompareFileTime\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, compare_file_time_re))
        {
            try
            {
                LPCWSTR filePath1 = string_to_lpwstr(match[1].str());
                LPCWSTR filePath2 = string_to_lpwstr(match[2].str());

                return handle_compare_file_time_sub_func(filePath1, filePath2, line_num, result_text, buffer);
                
                delete[] filePath1;
                delete[] filePath2;
            }
            catch (EX_IA ia)
            {
                FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                FileError::handle_file_exception(line_num, result_text, buffer, "CompareFileTime");
                return false;
            }
        }

        FileError::handle_file_invalid_call(line_num, result_text, buffer, "CompareFileTIme");
        return false;
    }
}

#endif // FILECONTROLS_HPP