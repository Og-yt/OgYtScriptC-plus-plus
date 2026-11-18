#ifndef FILECONTROLS_HPP
#define FILECONTROLS_HPP

#include <string>
#include <regex>
#include <map>

#include "../../ErrorLogic.hpp"
#include "../../ErrorMessages/Messages.hpp"

#include "FileController/FileControllerConfig.hpp"

#include "LPCWSTRToString.hpp"
#include "StringToIntMatch.hpp"
#include "UCharToStringMatch.hpp"

namespace FileControl
{
    namespace Go
    {
        /**
         *
         * @brief Chtimes function.
         *
         */
        inline bool handle_chtimes(const std::string &line,
                                   int line_num,
                                   std::string &result_text,
                                   Glib::RefPtr<Gtk::TextBuffer> buffer,
                                   bool is_imported,
                                   const std::map<std::string, std::string> &str_vars)
        {
            if (!is_imported)
            {
                ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "Chtimes()");
                return false;
            }

            static const std::regex chtimes_re("Chtimes\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, chtimes_re))
            {
                try
                {
                    return handle_chtimes_sub_func(
                        UCharToStringMatch(str_vars, 1, match),
                        StringToIntMatch(match, 2), StringToIntMatch(match, 3),
                        StringToIntMatch(match, 4), StringToIntMatch(match, 5),
                        StringToIntMatch(match, 6), StringToIntMatch(match, 7),
                        StringToIntMatch(match, 8), StringToIntMatch(match, 9),
                        StringToIntMatch(match, 10), StringToIntMatch(match, 11),
                        StringToIntMatch(match, 12), StringToIntMatch(match, 13),
                        StringToIntMatch(match, 14), StringToIntMatch(match, 15),
                        line_num, result_text, buffer);
                }
                catch (EX_IA ia)
                {
                    FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (EX_E e)
                {
                    FileError::handle_file_exception(line_num, result_text, buffer, "Chtimes");
                    return false;
                }
            }

            FileError::handle_file_invalid_call(line_num, result_text, buffer, "Chtimes");
            return false;
        }

        /**
         * 
         * @brief CreateTemp function.
         * 
         * @param fileName
         * @param content
         * 
         */
        inline bool handle_create_temp(const std::string &line,
                                       int line_num,
                                       std::string &result_text,
                                       Glib::RefPtr<Gtk::TextBuffer> buffer,
                                       bool is_imported,
                                       const std::map<std::string, std::string> &str_vars)
        {
            if (!is_imported)
            {
                ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "CreateTemp()");
                return false;
            }

            static const std::regex create_temp_re("CreateTemp\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, create_temp_re))
            {
                try
                {
                    return handle_create_temp_sub_func(UCharToStringMatch(str_vars, 1, match), UCharToStringMatch(str_vars, 2, match), line_num, result_text, buffer);
                }
                catch (EX_IA ia)
                {
                    FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (EX_E e)
                {
                    FileError::handle_file_exception(line_num, result_text, buffer, "CreateTemp");
                    return false;
                }
            }

            FileError::handle_file_invalid_call(line_num, result_text, buffer, "CreateTemp");
            return false;
        }

        /**
         * 
         * @brief OpenFile function
         * 
         * @param fileName
         * 
         */
        inline bool handle_open_file(const std::string &line,
                                     int line_num,
                                     std::string &result_text,
                                     Glib::RefPtr<Gtk::TextBuffer> buffer,
                                     bool is_imported,
                                     const std::map<std::string, std::string> &str_vars)
        {
            if (!is_imported)
            {
                ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "OpenFile()");
                return false;
            }

            static const std::regex open_file_re("OpenFile\\(\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, open_file_re))
            {
                try
                {
                    return handle_open_file_sub_func(UCharToStringMatch(str_vars, 1, match), line_num, result_text, buffer);
                }
                catch (EX_IA ia)
                {
                    FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (EX_E e)
                {
                    FileError::handle_file_exception(line_num, result_text, buffer, "OpenFile");
                    return false;
                }
            }

            FileError::handle_file_invalid_call(line_num, result_text, buffer, "OpenFile");
            return false;
        }

        /**
         * 
         * @brief OpenFileAppend function.
         * 
         * @param fileName
         * @param content
         * 
         */
        inline bool handle_open_file_append(const std::string &line,
                                            int line_num,
                                            std::string &result_text,
                                            Glib::RefPtr<Gtk::TextBuffer> buffer,
                                            bool is_imported,
                                            const std::map<std::string, std::string> &str_vars)
        {
            if (!is_imported)
            {
                ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "OpenFileAppend()");
                return false;
            }

            static const std::regex open_file_append_re("OpenFileAppend\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, open_file_append_re))
            {
                try
                {
                    return handle_open_file_append_sub_func(UCharToStringMatch(str_vars, 1, match), UCharToStringMatch(str_vars, 2, match), line_num, result_text, buffer);
                }
                catch (EX_IA ia)
                {
                    FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (EX_E e)
                {
                    FileError::handle_file_exception(line_num, result_text, buffer, "OpenFileAppend");
                    return false;
                }
            }

            FileError::handle_file_invalid_call(line_num, result_text, buffer, "OpenFileAppend");
            return false;
        }

        /**
         * 
         * @brief OpenInRoot function
         * 
         * @param rootPath
         * @param fileName
         * @param content
         * 
         */
        inline bool handle_open_in_root(const std::string &line,
                                        int line_num,
                                        std::string &result_text,
                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                        bool is_imported,
                                        const std::map<std::string, std::string> &str_vars)
        {
            if (!is_imported)
            {
                ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "OpenInRoot()");
                return false;
            }
            
            static const std::regex open_in_root_re("OpenInRoot\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, open_in_root_re))
            {
                try
                {
                    return handle_open_in_root_sub_func(UCharToStringMatch(str_vars, 1, match), UCharToStringMatch(str_vars, 2, match), UCharToStringMatch(str_vars, 3, match), line_num, result_text, buffer);
                }
                catch (EX_IA ia)
                {
                    FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (EX_E e)
                {
                    FileError::handle_file_exception(line_num, result_text, buffer, "OpenInRoot");
                    return false;
                }
            }
            
            FileError::handle_file_invalid_call(line_num, result_text, buffer, "OpenInRoot");
            return false;
        }

        /**
         * 
         * @brief ExpandEnv function
         * 
         */
        inline bool handle_expand_env(const std::string &line,
                                      int line_num,
                                      std::string &result_text,
                                      Glib::RefPtr<Gtk::TextBuffer> buffer,
                                      bool is_imported,
                                      const std::map<std::string, std::string> &str_vars)
        {
            if (!is_imported)
            {
                ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "ExpandEnv()");
                return false;
            }

            static const std::regex expand_env_re("ExpandEnv\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, expand_env_re))
            {
                try
                {
                    return handle_expand_env_sub_func(UCharToStringMatch(str_vars, 1, match), UCharToStringMatch(str_vars, 2, match), UCharToStringMatch(str_vars, 3, match), UCharToStringMatch(str_vars, 4, match), line_num, result_text, buffer);
                }
                catch (EX_IA ia)
                {
                    FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (EX_E e)
                {
                    FileError::handle_file_exception(line_num, result_text, buffer, "ExpandEnv");
                    return false;
                }
            }

            FileError::handle_file_invalid_call(line_num, result_text, buffer, "ExpandEnv");
            return false;
        }

        /**
         * 
         * @brief GetEnv function
         * 
         */
        inline bool handle_get_env(const std::string &line,
                                   int line_num,
                                   std::string &result_text,
                                   Glib::RefPtr<Gtk::TextBuffer> buffer,
                                   bool is_imported,
                                   const std::map<std::string, std::string> &str_vars)
        {
            if (!is_imported)
            {
                ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "GetEnv()");
                return false;
            }

            static const std::regex get_env_re("GetEnv\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, get_env_re))
            {
                try
                {
                    return handle_get_env_sub_func(UCharToStringMatch(str_vars, 1, match), UCharToStringMatch(str_vars, 2, match), UCharToStringMatch(str_vars, 3, match), UCharToStringMatch(str_vars, 4, match), line_num, result_text, buffer);
                }
                catch (EX_IA ia)
                {
                    FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (EX_E e)
                {
                    FileError::handle_file_exception(line_num, result_text, buffer, "GetEnv");
                    return false;
                }
            }

            FileError::handle_file_invalid_call(line_num, result_text, buffer, "GetEnv");
            return false;
        }

        /**
         * 
         * @brief LookupEnv function.
         * 
         */
        inline bool handle_lookup_env(const std::string &line,
                                      int line_num,
                                      std::string &result_text,
                                      Glib::RefPtr<Gtk::TextBuffer> buffer,
                                      bool is_imported,
                                      const std::map<std::string, std::string> &str_vars)
        {
            if (!is_imported)
            {
                ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "LookupEnv()");
                return false;
            }

            static const std::regex lookup_env_re("LookupEnv\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, lookup_env_re))
            {
                try
                {
                    return handle_lookup_env_sub_func(UCharToStringMatch(str_vars, 1, match), UCharToStringMatch(str_vars, 2, match), UCharToStringMatch(str_vars, 3, match), UCharToStringMatch(str_vars, 4, match), line_num, result_text, buffer);
                }
                catch (EX_IA ia)
                {
                    FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                    return false;
                }
                catch (EX_E e)
                {
                    FileError::handle_file_exception(line_num, result_text, buffer, "LookupEnv");
                    return false;
                }
            }

            FileError::handle_file_invalid_call(line_num, result_text, buffer, "LookupEnv");
            return false;
        }
    }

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

    /* CreateDirectory2W */
    inline bool handle_create_directory_2w(const std::string &line,
                                           int line_num,
                                           std::string &result_text,
                                           Glib::RefPtr<Gtk::TextBuffer> buffer,
                                           bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "CreateDirectory2W()");
            return false;
        }

        static const std::regex create_directory_2w_re("CreateDirectory2W\\(\\);");
        std::smatch match;

        if (std::regex_search(line, match, create_directory_2w_re))
        {
            try
            {
                LPCWSTR filePath = string_to_lpwstr(match[1].str());

                return handle_create_directory_2w_sub_func(filePath, line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                FileError::handle_file_exception(line_num, result_text, buffer, "CreateDirectoryw2W");
                return false;
            }
        }

        FileError::handle_file_invalid_call(line_num, result_text, buffer, "CreateDirectory2W");
        return false;
    }

    /* CreateFilew */
    inline bool handle_create_file_w(const std::string &line,
                                     int line_num,
                                     std::string &result_text,
                                     Glib::RefPtr<Gtk::TextBuffer> buffer,
                                     bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "CreateFileW()");
            return false;
        }

        static const std::regex create_file_w_re("CreateFileW\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, create_file_w_re))
        {
            try
            {
                LPCWSTR targetPath = string_to_lpwstr(match[1].str());
                std::string text = match[1].str();

                return handle_create_file_w_sub_func(targetPath, text, line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                FileError::handle_file_exception(line_num, result_text, buffer, "CreateFileW");
                return false;
            }
        }

        FileError::handle_file_invalid_call(line_num, result_text, buffer, "CreateFileW");
        return false;
    }

    /* DeleteFileW */
    inline bool handle_delete_file_w(const std::string &line,
                                     int line_num,
                                     std::string &result_text,
                                     Glib::RefPtr<Gtk::TextBuffer> buffer,
                                     bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "DeleteFileW()");
            return false;
        }

        static const std::regex delete_file_w_re("DeleteFileW\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, delete_file_w_re))
        {
            try
            {
                LPCWSTR targetPath = string_to_lpwstr(match[1].str());

                return handle_delete_file_w_sub_func(targetPath, line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                FileError::handle_file_exception(line_num, result_text, buffer, "DeleteFileW");
                return false;
            }
        }

        FileError::handle_file_invalid_call(line_num, result_text, buffer, "DeleteFileW");
        return false;
    }

    /* FileTimeToLocalFileTime */
    inline bool handle_file_time_to_local_file_time(const std::string &line,
                                                    int line_num,
                                                    std::string &result_text,
                                                    Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                    bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "FileTimeToLocalFileTime");
            return false;
        }

        static const std::regex file_time_to_local_file_time_re("FileTimeToLocalFileTime\\(\\);");
        std::smatch match;

        if (std::regex_search(line, match, file_time_to_local_file_time_re))
        {
            try
            {
                return handle_file_time_to_local_file_time_sub_func(line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                FileError::handle_file_exception(line_num, result_text, buffer, "FileTimeToLocalFileTime");
                return false;
            }
        }

        FileError::handle_file_invalid_call(line_num, result_text, buffer, "FileTimeToLocalFileTime");
        return false;
    }

    /* FindChangeNotification */
    inline bool handle_fild_change_notification(const std::string &line,
                                                int line_num,
                                                std::string &result_text,
                                                Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "FindChangeNotification()");
            return false;
        }

        static const std::regex find_change_notifiation_re("FindChangeNotification\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, find_change_notifiation_re))
        {
            try
            {
                LPCWSTR watchPath = string_to_lpwstr(match[1].str());

                return handle_find_change_nofinication_sub_func(watchPath, line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                FileError::handle_file_exception(line_num, result_text, buffer, "FindChangeNotification");
                return false;
            }
        }

        FileError::handle_file_invalid_call(line_num, result_text, buffer, "FindChangeNotification");
        return false;
    }

    /* FindFirstFileExW */
    inline bool handle_find_first_file_ex_w(const std::string &line,
                                            int line_num,
                                            std::string &result_text,
                                            Glib::RefPtr<Gtk::TextBuffer> buffer,
                                            bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "FindFirstFileExW()");
            return false;
        }

        static const std::regex find_first_file_ex_w_re("FindFirstFileExW\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, find_first_file_ex_w_re))
        {
            try
            {
                LPCWSTR targetPath = string_to_lpwstr(match[1].str());

                return handle_find_first_file_ex_w_sub_func(targetPath, line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                FileError::handle_file_exception(line_num, result_text, buffer, "FindFirstFileExW");
                return false;
            }
        }

        FileError::handle_file_invalid_call(line_num, result_text, buffer, "FindFirstFileExW");
        return false;
    }

    /* FindFirstStreamW */
    inline bool handle_find_first_stream_w(const std::string &line,
                                           int line_num,
                                           std::string &result_text,
                                           Glib::RefPtr<Gtk::TextBuffer> buffer,
                                           bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "FindFirstStreamW()");
            return false;
        }

        static const std::regex find_first_stream_w_re("FindFirstStreamW\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, find_first_stream_w_re))
        {
            try
            {
                LPCWSTR filePath = string_to_lpwstr(match[1].str());

                return handle_find_first_stream_w_sub_func(filePath, line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                FileError::handle_file_exception(line_num, result_text, buffer, "FindFirstStreamW");
                return false;
            }
        }

        FileError::handle_file_invalid_call(line_num, result_text, buffer, "FindFirstStreamW");
        return false;
    }

    /* FindFirstVolumeW */
    inline bool handle_find_first_volume_w(const std::string &line,
                                           int line_num,
                                           std::string &result_text,
                                           Glib::RefPtr<Gtk::TextBuffer> buffer,
                                           bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_net_imported(line_num, result_text, buffer, is_imported, "FindFirstVolumeW()");
            return false;
        }

        static const std::regex find_first_volume_w_re("FindFirstVolumeW\\(\\);");
        std::smatch match;

        if (std::regex_search(line, match, find_first_volume_w_re))
        {
            try
            {
                return handle_find_first_volume_w_sub_func(line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                FileError::handle_file_exception(line_num, result_text, buffer, "FindFirstVolumeW");
                return false;
            }
        }

        FileError::handle_file_invalid_call(line_num, result_text, buffer, "FindFirstVolumeW");
        return false;
    }

    /* GetCompressedFileSizeW */
    inline bool handle_get_compressed_file_size_w(const std::string &line,
                                                  int line_num,
                                                  std::string &result_text,
                                                  Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                  bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "GetCompressedFileSizeW()");
            return false;
        }

        static const std::regex get_compressed_file_size_w_re("GetCompressedFileSizeW\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, get_compressed_file_size_w_re))
        {
            try
            {
                LPCWSTR filePath = string_to_lpwstr(match[1].str());

                return handle_get_compressed_file_size_w_sub_func(filePath, line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                FileError::handle_file_exception(line_num, result_text, buffer, "GetCompressedFileSizeW");
                return false;
            }
        }

        FileError::handle_file_invalid_call(line_num, result_text, buffer, "GetCompressedFileSizeW");
        return false;
    }

    /* GetDiskFreeSpaceExW */
    inline bool handle_get_disk_free_space_ex_w(const std::string &line,
                                                int line_num,
                                                std::string &result_text,
                                                Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "GetDiskFreeSpaceExW()");
            return false;
        }

        static const std::regex get_disk_free_space_ex_w_re("GetDiskFreeSpaceExW\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, get_disk_free_space_ex_w_re))
        {
            try
            {
                LPCWSTR dirName = string_to_lpwstr(match[1].str());

                return handle_get_disk_free_space_ex_w_sub_func(dirName, line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                FileError::handle_file_exception(line_num, result_text, buffer, "GetDiskFreeSpaceExW");
                return false;
            }
        }

        FileError::handle_file_invalid_call(line_num, result_text, buffer, "GetDiskFreeSpaceExW");
        return false;
    }

    /* GetDiskFreeSpaceW */
    inline bool handle_get_disk_free_space_w(const std::string &line,
                                             int line_num,
                                             std::string &result_text,
                                             Glib::RefPtr<Gtk::TextBuffer> buffer,
                                             bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "GetDiskFreeSpaceW()");
            return false;
        }

        static const std::regex get_disk_free_space_w_re("GetDiskFreeSpaceW\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, get_disk_free_space_w_re))
        {
            try
            {
                LPCWSTR dirName = string_to_lpwstr(match[1].str());

                return handle_get_disk_free_space_w_sub_func(dirName, line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                FileError::handle_file_exception(line_num, result_text, buffer, "GetDiskFreeSpaceW");
                return false;
            }
        }

        FileError::handle_file_invalid_call(line_num, result_text, buffer, "GetDiskFreeSpaceW");
        return false;
    }

    /* GetDriveTypeW */
    inline bool handle_get_drive_type_w(const std::string &line,
                                        int line_num,
                                        std::string &result_text,
                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                        bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "GetDriveTypeW()");
            return false;
        }

        static const std::regex get_drive_type_w_re("GetDriveTypeW\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, get_drive_type_w_re))
        {
            try
            {
                LPCWSTR root = string_to_lpwstr(match[1].str());

                return handle_get_drive_type_w_sub_func(root, line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                FileError::handle_file_exception(line_num, result_text, buffer, "GetDriveTypeW");
                return false;
            }
        }

        FileError::handle_file_invalid_call(line_num, result_text, buffer, "GetDriveTypeW");
        return false;
    }

    /* GetFileAttributesExW */
    inline bool handle_get_file_attributes_ex_w(const std::string &line,
                                                int line_num,
                                                std::string &result_text,
                                                Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "GetFileAttributesExW()");
            return false;
        }

        static const std::regex get_file_attributes_ex_w_re("GetFileAttributesExW\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, get_file_attributes_ex_w_re))
        {
            try
            {
                LPCWSTR filePath = string_to_lpwstr(match[1].str());

                return handle_get_file_attributes_ex_w_sub_func(filePath, line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                FileError::handle_file_exception(line_num, result_text, buffer, "GetFileAttributesExW");
                return false;
            }
        }

        FileError::handle_file_invalid_call(line_num, result_text, buffer, "GetFileAttributesExW");
        return false;
    }

    /* GetFileAttributesW */
    inline bool handle_get_file_attributes_w(const std::string &line,
                                             int line_num,
                                             std::string &result_text,
                                             Glib::RefPtr<Gtk::TextBuffer> buffer,
                                             bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "GetFileAttributesW()");
            return false;
        }

        static const std::regex get_file_attributes_w_re("GetFileAttributesW\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, get_file_attributes_w_re))
        {
            try
            {
                LPCWSTR filePath = string_to_lpwstr(match[1].str());

                return handle_get_file_attributes_w_sub_func(filePath, line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                FileError::handle_file_exception(line_num, result_text, buffer, "GetFileAttributesW");
                return false;
            }
        }

        FileError::handle_file_invalid_call(line_num, result_text, buffer, "GetFileAttributesW");
        return false;
    }

    /* GetFileSizeEx */
    inline bool handle_get_file_size_ex(const std::string &line,
                                        int line_num,
                                        std::string &result_text,
                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                        bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "GetFileSizeEx()");
            return false;
        }

        static const std::regex get_file_size_ex_re("GetFileSizeEx\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, get_file_size_ex_re))
        {
            try
            {
                LPCWSTR filePath = string_to_lpwstr(match[1].str());

                return handle_get_file_size_ex_sub_func(filePath, line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                FileError::handle_file_exception(line_num, result_text, buffer, "GetFileSizeEx");
                return false;
            }
        }

        FileError::handle_file_invalid_call(line_num, result_text, buffer, "GetFileSizeEx");
        return false;
    }

    /* GetFileTime */
    inline bool handle_get_file_time(const std::string &line,
                                     int line_num,
                                     std::string &result_text,
                                     Glib::RefPtr<Gtk::TextBuffer> buffer,
                                     bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "GetFileTime()");
            return false;
        }

        static const std::regex get_file_time_re("GetFileTime\\(\\s*([^;]+)\\s*\\));");
        std::smatch match;

        if (std::regex_search(line, match, get_file_time_re))
        {
            try
            {
                LPCWSTR filePath = string_to_lpwstr(match[1].str());
                return handle_get_file_time_sub_func(filePath, line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                FileError::handle_file_exception(line_num, result_text, buffer, "GetFileTime");
                return false;
            }
        }

        FileError::handle_file_invalid_call(line_num, result_text, buffer, "GetFileTime");
        return false;
    }

    /* GetFileType */
    inline bool handle_get_file_type(const std::string &line,
                                     int line_num,
                                     std::string &result_text,
                                     Glib::RefPtr<Gtk::TextBuffer> buffer,
                                     bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "GetFileType()");
            return false;
        }

        static const std::regex get_file_type_re("GetFileType\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, get_file_type_re))
        {
            try
            {
                LPCWSTR filePath = string_to_lpwstr(match[1].str());

                return handle_get_file_type_sub_func(filePath, line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                FileError::handle_file_exception(line_num, result_text, buffer, "GetFileType");
                return false;
            }
        }

        FileError::handle_file_invalid_call(line_num, result_text, buffer, "GetFileType");
        return false;
    }

    /* GetFinalPathNameByHandleW */
    inline bool handle_get_final_path_name_by_handle_w(const std::string &line,
                                                       int line_num,
                                                       std::string &result_text,
                                                       Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                       bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "GetFinalPathNameByHandleW()");
            return false;
        }

        static const std::regex get_final_path_name_by_handle_w_re("GetFinalPathNameByHandleW\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, get_final_path_name_by_handle_w_re))
        {
            try
            {
                LPCWSTR filePath = string_to_lpwstr(match[1].str());

                return handle_get_final_path_name_by_handle_w_sub_func(filePath, line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                FileError::handle_file_exception(line_num, result_text, buffer, "GetFinalPathNameByHandleW");
                return false;
            }
        }

        FileError::handle_file_invalid_call(line_num, result_text, buffer, "GetFinalPathNameByHandleW");
        return false;
    }

    /* GetFullPathNameW */
    inline bool handle_get_full_path_name_w(const std::string &line,
                                            int line_num,
                                            std::string &result_text,
                                            Glib::RefPtr<Gtk::TextBuffer> buffer,
                                            bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_file_imported(line_num, result_text, buffer, is_imported, "GetFullPathNameW()");
            return false;
        }

        static const std::regex get_full_path_name_w_re("GetFullPathNameW\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, get_full_path_name_w_re))
        {
            try
            {
                LPCWSTR filePath = string_to_lpwstr(match[1].str());

                return handle_get_full_path_name_w_sub_func(filePath, line_num, result_text, buffer);
            }
            catch (EX_IA ia)
            {
                FileError::handle_file_invalid_argument(line_num, result_text, buffer);
                return false;
            }
            catch (EX_E e)
            {
                FileError::handle_file_exception(line_num, result_text, buffer, "GetFullPathNameW");
                return false;
            }
        }

        FileError::handle_file_invalid_call(line_num, result_text, buffer, "GetFullPathNameW");
        return false;
    }
}

#endif // FILECONTROLS_HPP