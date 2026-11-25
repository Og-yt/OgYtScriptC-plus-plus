#ifndef MATHEMATICSCOUNTER_HPP
#define MATHEMATICSCOUNTER_HPP

#include <cstddef>
#include <string>
#include <map>
#include <regex>
#include "../../ErrorLogic.hpp"

// 1 arg Math function
inline bool math_arg_1(std::map<std::string, double> &double_vars,
                       const std::map<std::string, int> &int_vars,
                       const std::string &arg_str,
                       long long &arg_val,
                       int line_num,
                       std::string &result_text,
                       Glib::RefPtr<Gtk::TextBuffer> buffer,
                       const std::string &math_func_name,
                       const std::string &arg_name)
{
    if (double_vars.count(arg_str))
    {
        arg_val = double_vars.at(arg_str);
    }
    else if (int_vars.count(arg_str))
    {
        arg_val = static_cast<long long>(int_vars.at(arg_str));
    }
    else
    {
        try
        {
            arg_val = std::stod(arg_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg_name + " for " + math_func_name + ". '" + arg_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    return true;
}

inline bool math_arg_1_double(std::map<std::string, double> &double_vars,
                              const std::map<std::string, int> &int_vars,
                              const std::string &arg_str,
                              double &arg_val,
                              int line_num,
                              std::string &result_text,
                              Glib::RefPtr<Gtk::TextBuffer> buffer,
                              const std::string &math_func_name,
                              const std::string &arg_name);

class MathArgumentParser
{
public:
    MathArgumentParser(const std::smatch &match,
                       std::map<std::string, double> &double_vars,
                       const std::map<std::string, int> &int_vars,
                       int line_num,
                       std::string &result_text,
                       Glib::RefPtr<Gtk::TextBuffer> buffer,
                       int argument_capture_offset = 1)
        : match_(match),
          double_vars_(double_vars),
          int_vars_(int_vars),
          line_num_(line_num),
          result_text_(result_text),
          buffer_(buffer),
          argument_capture_offset_(argument_capture_offset)
    {
    }

    long long arg(int idx, const std::string &func_name)
    {
        return static_cast<long long>(arg_double(idx, func_name));
    }

    double arg_double(int idx, const std::string &func_name)
    {
        std::string arg_str;
        std::string arg_name;
        if (!get_argument_text(idx, func_name, arg_str, arg_name))
        {
            return 0.0;
        }

        double value = 0.0;
        if (!math_arg_1_double(double_vars_, int_vars_, arg_str, value,
                               line_num_, result_text_, buffer_,
                               func_name, arg_name))
        {
            valid_ = false;
        }
        return value;
    }

    bool arg_jud(long long (&arg_values)[11], const std::string &func_name)
    {
        const int count = get_argument_count(func_name);
        if (count < 0)
        {
            return false;
        }

        for (int idx = 1; idx <= count; ++idx)
        {
            arg_values[idx - 1] = arg(idx, func_name);
            if (!valid())
            {
                return false;
            }
        }

        return true;
    }

    bool arg_double_jud(double (&arg_values)[11], const std::string &func_name)
    {
        const int count = get_argument_count(func_name);
        if (count < 0)
        {
            return false;
        }

        for (int idx = 1; idx <= count; ++idx)
        {
            arg_values[idx - 1] = arg_double(idx, func_name);
            if (!valid())
            {
                return false;
            }
        }

        return true;
    }

    bool valid() const
    {
        return valid_;
    }

private:
    bool get_argument_text(int idx,
                           const std::string &func_name,
                           std::string &arg_str,
                           std::string &arg_name)
    {
        if (idx < 1 || idx > 11)
        {
            result_text_ += ErrorLogic::build_msg(
                line_num_, "Invalid argument index for " + func_name + ".");
            ErrorLogic::highlight_line(buffer_, line_num_);
            valid_ = false;
            return false;
        }

        const int match_index = idx + argument_capture_offset_;
        if (match_index < 0 ||
            static_cast<std::size_t>(match_index) >= match_.size())
        {
            result_text_ += ErrorLogic::build_msg(
                line_num_, "Invalid argument index for " + func_name + ".");
            ErrorLogic::highlight_line(buffer_, line_num_);
            valid_ = false;
            return false;
        }

        arg_str = match_[match_index].str();
        const std::size_t first = arg_str.find_first_not_of(" \t\r\n");
        if (first == std::string::npos)
        {
            arg_str.clear();
        }
        else
        {
            const std::size_t last = arg_str.find_last_not_of(" \t\r\n");
            arg_str = arg_str.substr(first, last - first + 1);
        }

        arg_name = "'" + std::string(1, static_cast<char>('a' + idx - 1)) + "'";
        return true;
    }

    int get_argument_count(const std::string &func_name)
    {
        const int count =
            static_cast<int>(match_.size()) - argument_capture_offset_ - 1;
        if (count < 0 || count > 11)
        {
            result_text_ += ErrorLogic::build_msg(
                line_num_, "Invalid argument count for " + func_name + ".");
            ErrorLogic::highlight_line(buffer_, line_num_);
            valid_ = false;
            return -1;
        }

        return count;
    }

    const std::smatch &match_;
    std::map<std::string, double> &double_vars_;
    const std::map<std::string, int> &int_vars_;
    int line_num_;
    std::string &result_text_;
    Glib::RefPtr<Gtk::TextBuffer> buffer_;
    int argument_capture_offset_;
    bool valid_ = true;
};

inline bool math_arg_1_double(std::map<std::string, double> &double_vars,
                              const std::map<std::string, int> &int_vars,
                              const std::string &arg_str,
                              double &arg_val,
                              int line_num,
                              std::string &result_text,
                              Glib::RefPtr<Gtk::TextBuffer> buffer,
                              const std::string &math_func_name,
                              const std::string &arg_name)
{
    if (double_vars.count(arg_str))
    {
        arg_val = double_vars.at(arg_str);
    }
    else if (int_vars.count(arg_str))
    {
        arg_val = static_cast<long long>(int_vars.at(arg_str));
    }
    else
    {
        try
        {
            arg_val = std::stod(arg_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg_name + " for " + math_func_name + ". '" + arg_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    return true;
}

// 2 arg Math function
inline bool math_arg_2(std::map<std::string, double> &double_vars,
                       const std::map<std::string, int> &int_vars,
                       const std::string &arg1_str,
                       const std::string &arg2_str,
                       long long &arg1_val,
                       long long &arg2_val,
                       int line_num,
                       std::string &result_text,
                       Glib::RefPtr<Gtk::TextBuffer> buffer,
                       const std::string &math_func_name,
                       const std::string &arg1_name,
                       const std::string &arg2_name)
{
    if (double_vars.count(arg1_str))
    {
        arg1_val = double_vars.at(arg1_str);
    }
    else if (int_vars.count(arg1_str))
    {
        arg1_val = static_cast<long long>(int_vars.at(arg1_str));
    }
    else
    {
        try
        {
            arg1_val = std::stod(arg1_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg1_name + " for " + math_func_name + ". '" + arg1_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg2_str))
    {
        arg2_val = double_vars.at(arg2_str);
    }
    else if (int_vars.count(arg2_str))
    {
        arg2_val = static_cast<long long>(int_vars.at(arg2_str));
    }
    else
    {
        try
        {
            arg2_val = std::stod(arg2_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg2_name + " for " + math_func_name + ". '" + arg2_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    return true;
}

inline bool math_arg_2_double(std::map<std::string, double> &double_vars,
                              const std::map<std::string, int> &int_vars,
                              const std::string &arg1_str,
                              const std::string &arg2_str,
                              double &arg1_val,
                              double &arg2_val,
                              int line_num,
                              std::string &result_text,
                              Glib::RefPtr<Gtk::TextBuffer> buffer,
                              const std::string &math_func_name,
                              const std::string &arg1_name,
                              const std::string &arg2_name)
{
    if (double_vars.count(arg1_str))
    {
        arg1_val = double_vars.at(arg1_str);
    }
    else if (int_vars.count(arg1_str))
    {
        arg1_val = static_cast<long long>(int_vars.at(arg1_str));
    }
    else
    {
        try
        {
            arg1_val = std::stod(arg1_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg1_name + " for " + math_func_name + ". '" + arg1_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg2_str))
    {
        arg2_val = double_vars.at(arg2_str);
    }
    else if (int_vars.count(arg2_str))
    {
        arg2_val = static_cast<long long>(int_vars.at(arg2_str));
    }
    else
    {
        try
        {
            arg2_val = std::stod(arg2_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg2_name + " for " + math_func_name + ". '" + arg2_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    return true;
}

// 3 arg Math function
inline bool math_arg_3(std::map<std::string, double> &double_vars,
                       const std::map<std::string, int> &int_vars,
                       const std::string &arg1_str,
                       const std::string &arg2_str,
                       const std::string &arg3_str,
                       long long &arg1_val,
                       long long &arg2_val,
                       long long &arg3_val,
                       int line_num,
                       std::string &result_text,
                       Glib::RefPtr<Gtk::TextBuffer> buffer,
                       const std::string &math_func_name,
                       const std::string &arg1_name,
                       const std::string &arg2_name,
                       const std::string &arg3_name)
{
    if (double_vars.count(arg1_str))
    {
        arg1_val = double_vars.at(arg1_str);
    }
    else if (int_vars.count(arg1_str))
    {
        arg1_val = static_cast<long long>(int_vars.at(arg1_str));
    }
    else
    {
        try
        {
            arg1_val = std::stod(arg1_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg1_name + " for " + math_func_name + ". '" + arg1_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg2_str))
    {
        arg2_val = double_vars.at(arg2_str);
    }
    else if (int_vars.count(arg2_str))
    {
        arg2_val = static_cast<long long>(int_vars.at(arg2_str));
    }
    else
    {
        try
        {
            arg2_val = std::stod(arg2_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg2_name + " for " + math_func_name + ". '" + arg2_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg3_str))
    {
        arg3_val = double_vars.at(arg3_str);
    }
    else if (int_vars.count(arg3_str))
    {
        arg3_val = static_cast<long long>(int_vars.at(arg3_str));
    }
    else
    {
        try
        {
            arg3_val = std::stod(arg3_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg3_name + " for " + math_func_name + ". '" + arg3_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    return true;
}

inline bool math_arg_3_double(std::map<std::string, double> &double_vars,
                              const std::map<std::string, int> &int_vars,
                              const std::string &arg1_str,
                              const std::string &arg2_str,
                              const std::string &arg3_str,
                              double &arg1_val,
                              double &arg2_val,
                              double &arg3_val,
                              int line_num,
                              std::string &result_text,
                              Glib::RefPtr<Gtk::TextBuffer> buffer,
                              const std::string &math_func_name,
                              const std::string &arg1_name,
                              const std::string &arg2_name,
                              const std::string &arg3_name)
{
    if (double_vars.count(arg1_str))
    {
        arg1_val = double_vars.at(arg1_str);
    }
    else if (int_vars.count(arg1_str))
    {
        arg1_val = static_cast<long long>(int_vars.at(arg1_str));
    }
    else
    {
        try
        {
            arg1_val = std::stod(arg1_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg1_name + " for " + math_func_name + ". '" + arg1_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg2_str))
    {
        arg2_val = double_vars.at(arg2_str);
    }
    else if (int_vars.count(arg2_str))
    {
        arg2_val = static_cast<long long>(int_vars.at(arg2_str));
    }
    else
    {
        try
        {
            arg2_val = std::stod(arg2_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg2_name + " for " + math_func_name + ". '" + arg2_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg3_str))
    {
        arg3_val = double_vars.at(arg3_str);
    }
    else if (int_vars.count(arg3_str))
    {
        arg3_val = static_cast<long long>(int_vars.at(arg3_str));
    }
    else
    {
        try
        {
            arg3_val = std::stod(arg3_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg3_name + " for " + math_func_name + ". '" + arg3_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    return true;
}

inline bool math_arg_4(std::map<std::string, double> &double_vars,
                       const std::map<std::string, int> &int_vars,
                       const std::string &arg1_str,
                       const std::string &arg2_str,
                       const std::string &arg3_str,
                       const std::string &arg4_str,
                       long long &arg1_val,
                       long long &arg2_val,
                       long long &arg3_val,
                       long long &arg4_val,
                       int line_num,
                       std::string &result_text,
                       Glib::RefPtr<Gtk::TextBuffer> buffer,
                       const std::string &math_func_name,
                       const std::string &arg1_name,
                       const std::string &arg2_name,
                       const std::string &arg3_name,
                       const std::string &arg4_name)
{
    if (double_vars.count(arg1_str))
    {
        arg1_val = double_vars.at(arg1_str);
    }
    else if (int_vars.count(arg1_str))
    {
        arg1_val = static_cast<long long>(int_vars.at(arg1_str));
    }
    else
    {
        try
        {
            arg1_val = std::stod(arg1_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg1_name + " for " + math_func_name + ". '" + arg1_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg2_str))
    {
        arg2_val = double_vars.at(arg2_str);
    }
    else if (int_vars.count(arg2_str))
    {
        arg2_val = static_cast<long long>(int_vars.at(arg2_str));
    }
    else
    {
        try
        {
            arg2_val = std::stod(arg2_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg2_name + " for " + math_func_name + ". '" + arg2_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg3_str))
    {
        arg3_val = double_vars.at(arg3_str);
    }
    else if (int_vars.count(arg3_str))
    {
        arg3_val = static_cast<long long>(int_vars.at(arg3_str));
    }
    else
    {
        try
        {
            arg3_val = std::stod(arg3_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg3_name + " for " + math_func_name + ". '" + arg3_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg4_str))
    {
        arg4_val = double_vars.at(arg4_str);
    }
    else if (int_vars.count(arg4_str))
    {
        arg4_val = static_cast<long long>(int_vars.at(arg4_str));
    }
    else
    {
        try
        {
            arg4_val = std::stod(arg4_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg4_name + " for " + math_func_name + ". '" + arg4_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    return true;
}

inline bool math_arg_4_double(std::map<std::string, double> &double_vars,
                              const std::map<std::string, int> &int_vars,
                              const std::string &arg1_str,
                              const std::string &arg2_str,
                              const std::string &arg3_str,
                              const std::string &arg4_str,
                              double &arg1_val,
                              double &arg2_val,
                              double &arg3_val,
                              double &arg4_val,
                              int line_num,
                              std::string &result_text,
                              Glib::RefPtr<Gtk::TextBuffer> buffer,
                              const std::string &math_func_name,
                              const std::string &arg1_name,
                              const std::string &arg2_name,
                              const std::string &arg3_name,
                              const std::string &arg4_name)
{
    if (double_vars.count(arg1_str))
    {
        arg1_val = double_vars.at(arg1_str);
    }
    else if (int_vars.count(arg1_str))
    {
        arg1_val = static_cast<long long>(int_vars.at(arg1_str));
    }
    else
    {
        try
        {
            arg1_val = std::stod(arg1_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg1_name + " for " + math_func_name + ". '" + arg1_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg2_str))
    {
        arg2_val = double_vars.at(arg2_str);
    }
    else if (int_vars.count(arg2_str))
    {
        arg2_val = static_cast<long long>(int_vars.at(arg2_str));
    }
    else
    {
        try
        {
            arg2_val = std::stod(arg2_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg2_name + " for " + math_func_name + ". '" + arg2_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg3_str))
    {
        arg3_val = double_vars.at(arg3_str);
    }
    else if (int_vars.count(arg3_str))
    {
        arg3_val = static_cast<long long>(int_vars.at(arg3_str));
    }
    else
    {
        try
        {
            arg3_val = std::stod(arg3_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg3_name + " for " + math_func_name + ". '" + arg3_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg4_str))
    {
        arg4_val = double_vars.at(arg4_str);
    }
    else if (int_vars.count(arg4_str))
    {
        arg4_val = static_cast<long long>(int_vars.at(arg4_str));
    }
    else
    {
        try
        {
            arg4_val = std::stod(arg4_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg4_name + " for " + math_func_name + ". '" + arg4_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    return true;
}

inline bool math_arg_5(std::map<std::string, double> &double_vars,
                       const std::map<std::string, int> &int_vars,
                       const std::string &arg1_str,
                       const std::string &arg2_str,
                       const std::string &arg3_str,
                       const std::string &arg4_str,
                       const std::string &arg5_str,
                       long long &arg1_val,
                       long long &arg2_val,
                       long long &arg3_val,
                       long long &arg4_val,
                       long long &arg5_val,
                       int line_num,
                       std::string &result_text,
                       Glib::RefPtr<Gtk::TextBuffer> buffer,
                       const std::string &math_func_name,
                       const std::string &arg1_name,
                       const std::string &arg2_name,
                       const std::string &arg3_name,
                       const std::string &arg4_name,
                       const std::string &arg5_name)
{
    if (double_vars.count(arg1_str))
    {
        arg1_val = double_vars.at(arg1_str);
    }
    else if (int_vars.count(arg1_str))
    {
        arg1_val = static_cast<long long>(int_vars.at(arg1_str));
    }
    else
    {
        try
        {
            arg1_val = std::stod(arg1_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg1_name + " for " + math_func_name + ". '" + arg1_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg2_str))
    {
        arg2_val = double_vars.at(arg2_str);
    }
    else if (int_vars.count(arg2_str))
    {
        arg2_val = static_cast<long long>(int_vars.at(arg2_str));
    }
    else
    {
        try
        {
            arg2_val = std::stod(arg2_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg2_name + " for " + math_func_name + ". '" + arg2_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg3_str))
    {
        arg3_val = double_vars.at(arg3_str);
    }
    else if (int_vars.count(arg3_str))
    {
        arg3_val = static_cast<long long>(int_vars.at(arg3_str));
    }
    else
    {
        try
        {
            arg3_val = std::stod(arg3_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg3_name + " for " + math_func_name + ". '" + arg3_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg4_str))
    {
        arg4_val = double_vars.at(arg4_str);
    }
    else if (int_vars.count(arg4_str))
    {
        arg4_val = static_cast<long long>(int_vars.at(arg4_str));
    }
    else
    {
        try
        {
            arg4_val = std::stod(arg4_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg4_name + " for " + math_func_name + ". '" + arg4_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg5_str))
    {
        arg5_val = double_vars.at(arg5_str);
    }
    else if (int_vars.count(arg5_str))
    {
        arg5_val = static_cast<long long>(int_vars.at(arg5_str));
    }
    else
    {
        try
        {
            arg5_val = std::stod(arg5_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg5_name + " for " + math_func_name + ". '" + arg5_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    return true;
}

inline bool math_arg_6(std::map<std::string, double> &double_vars,
                       const std::map<std::string, int> &int_vars,
                       const std::string &arg1_str,
                       const std::string &arg2_str,
                       const std::string &arg3_str,
                       const std::string &arg4_str,
                       const std::string &arg5_str,
                       const std::string &arg6_str,
                       long long &arg1_val,
                       long long &arg2_val,
                       long long &arg3_val,
                       long long &arg4_val,
                       long long &arg5_val,
                       long long &arg6_val,
                       int line_num,
                       std::string &result_text,
                       Glib::RefPtr<Gtk::TextBuffer> buffer,
                       const std::string &math_func_name,
                       const std::string &arg1_name,
                       const std::string &arg2_name,
                       const std::string &arg3_name,
                       const std::string &arg4_name,
                       const std::string &arg5_name,
                       const std::string &arg6_name)
{
    if (double_vars.count(arg1_str))
    {
        arg1_val = double_vars.at(arg1_str);
    }
    else if (int_vars.count(arg1_str))
    {
        arg1_val = static_cast<long long>(int_vars.at(arg1_str));
    }
    else
    {
        try
        {
            arg1_val = std::stod(arg1_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg1_name + " for " + math_func_name + ". '" + arg1_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg2_str))
    {
        arg2_val = double_vars.at(arg2_str);
    }
    else if (int_vars.count(arg2_str))
    {
        arg2_val = static_cast<long long>(int_vars.at(arg2_str));
    }
    else
    {
        try
        {
            arg2_val = std::stod(arg2_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg2_name + " for " + math_func_name + ". '" + arg2_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg3_str))
    {
        arg3_val = double_vars.at(arg3_str);
    }
    else if (int_vars.count(arg3_str))
    {
        arg3_val = static_cast<long long>(int_vars.at(arg3_str));
    }
    else
    {
        try
        {
            arg3_val = std::stod(arg3_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg3_name + " for " + math_func_name + ". '" + arg3_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg4_str))
    {
        arg4_val = double_vars.at(arg4_str);
    }
    else if (int_vars.count(arg4_str))
    {
        arg4_val = static_cast<long long>(int_vars.at(arg4_str));
    }
    else
    {
        try
        {
            arg4_val = std::stod(arg4_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg4_name + " for " + math_func_name + ". '" + arg4_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg5_str))
    {
        arg5_val = double_vars.at(arg5_str);
    }
    else if (int_vars.count(arg5_str))
    {
        arg5_val = static_cast<long long>(int_vars.at(arg5_str));
    }
    else
    {
        try
        {
            arg5_val = std::stod(arg5_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg5_name + " for " + math_func_name + ". '" + arg5_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg6_str))
    {
        arg6_val = double_vars.at(arg6_str);
    }
    else if (int_vars.count(arg6_str))
    {
        arg6_val = static_cast<long long>(int_vars.at(arg6_str));
    }
    else
    {
        try
        {
            arg6_val = std::stod(arg6_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg6_name + " for " + math_func_name + ". '" + arg6_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    return true;
}

inline bool math_arg_6_double(std::map<std::string, double> &double_vars,
                              const std::map<std::string, int> &int_vars,
                              const std::string &arg1_str,
                              const std::string &arg2_str,
                              const std::string &arg3_str,
                              const std::string &arg4_str,
                              const std::string &arg5_str,
                              const std::string &arg6_str,
                              double &arg1_val,
                              double &arg2_val,
                              double &arg3_val,
                              double &arg4_val,
                              double &arg5_val,
                              double &arg6_val,
                              int line_num,
                              std::string &result_text,
                              Glib::RefPtr<Gtk::TextBuffer> buffer,
                              const std::string &math_func_name,
                              const std::string &arg1_name,
                              const std::string &arg2_name,
                              const std::string &arg3_name,
                              const std::string &arg4_name,
                              const std::string &arg5_name,
                              const std::string &arg6_name)
{
    if (double_vars.count(arg1_str))
    {
        arg1_val = double_vars.at(arg1_str);
    }
    else if (int_vars.count(arg1_str))
    {
        arg1_val = static_cast<long long>(int_vars.at(arg1_str));
    }
    else
    {
        try
        {
            arg1_val = std::stod(arg1_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg1_name + " for " + math_func_name + ". '" + arg1_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg2_str))
    {
        arg2_val = double_vars.at(arg2_str);
    }
    else if (int_vars.count(arg2_str))
    {
        arg2_val = static_cast<long long>(int_vars.at(arg2_str));
    }
    else
    {
        try
        {
            arg2_val = std::stod(arg2_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg2_name + " for " + math_func_name + ". '" + arg2_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg3_str))
    {
        arg3_val = double_vars.at(arg3_str);
    }
    else if (int_vars.count(arg3_str))
    {
        arg3_val = static_cast<long long>(int_vars.at(arg3_str));
    }
    else
    {
        try
        {
            arg3_val = std::stod(arg3_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg3_name + " for " + math_func_name + ". '" + arg3_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg4_str))
    {
        arg4_val = double_vars.at(arg4_str);
    }
    else if (int_vars.count(arg4_str))
    {
        arg4_val = static_cast<long long>(int_vars.at(arg4_str));
    }
    else
    {
        try
        {
            arg4_val = std::stod(arg4_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg4_name + " for " + math_func_name + ". '" + arg4_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg5_str))
    {
        arg5_val = double_vars.at(arg5_str);
    }
    else if (int_vars.count(arg5_str))
    {
        arg5_val = static_cast<long long>(int_vars.at(arg5_str));
    }
    else
    {
        try
        {
            arg5_val = std::stod(arg5_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg5_name + " for " + math_func_name + ". '" + arg5_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg6_str))
    {
        arg6_val = double_vars.at(arg6_str);
    }
    else if (int_vars.count(arg6_str))
    {
        arg6_val = static_cast<long long>(int_vars.at(arg6_str));
    }
    else
    {
        try
        {
            arg6_val = std::stod(arg6_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg6_name + " for " + math_func_name + ". '" + arg6_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    return true;
}

inline bool math_arg_7(std::map<std::string, double> &double_vars,
                       const std::map<std::string, int> &int_vars,
                       const std::string &arg1_str,
                       const std::string &arg2_str,
                       const std::string &arg3_str,
                       const std::string &arg4_str,
                       const std::string &arg5_str,
                       const std::string &arg6_str,
                       const std::string &arg7_str,
                       long long &arg1_val,
                       long long &arg2_val,
                       long long &arg3_val,
                       long long &arg4_val,
                       long long &arg5_val,
                       long long &arg6_val,
                       long long &arg7_val,
                       int line_num,
                       std::string &result_text,
                       Glib::RefPtr<Gtk::TextBuffer> buffer,
                       const std::string &math_func_name,
                       const std::string &arg1_name,
                       const std::string &arg2_name,
                       const std::string &arg3_name,
                       const std::string &arg4_name,
                       const std::string &arg5_name,
                       const std::string &arg6_name,
                       const std::string &arg7_name)
{
    if (double_vars.count(arg1_str))
    {
        arg1_val = double_vars.at(arg1_str);
    }
    else if (int_vars.count(arg1_str))
    {
        arg1_val = static_cast<long long>(int_vars.at(arg1_str));
    }
    else
    {
        try
        {
            arg1_val = std::stod(arg1_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg1_name + " for " + math_func_name + ". '" + arg1_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg2_str))
    {
        arg2_val = double_vars.at(arg2_str);
    }
    else if (int_vars.count(arg2_str))
    {
        arg2_val = static_cast<long long>(int_vars.at(arg2_str));
    }
    else
    {
        try
        {
            arg2_val = std::stod(arg2_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg2_name + " for " + math_func_name + ". '" + arg2_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg3_str))
    {
        arg3_val = double_vars.at(arg3_str);
    }
    else if (int_vars.count(arg3_str))
    {
        arg3_val = static_cast<long long>(int_vars.at(arg3_str));
    }
    else
    {
        try
        {
            arg3_val = std::stod(arg3_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg3_name + " for " + math_func_name + ". '" + arg3_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg4_str))
    {
        arg4_val = double_vars.at(arg4_str);
    }
    else if (int_vars.count(arg4_str))
    {
        arg4_val = static_cast<long long>(int_vars.at(arg4_str));
    }
    else
    {
        try
        {
            arg4_val = std::stod(arg4_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg4_name + " for " + math_func_name + ". '" + arg4_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg5_str))
    {
        arg5_val = double_vars.at(arg5_str);
    }
    else if (int_vars.count(arg5_str))
    {
        arg5_val = static_cast<long long>(int_vars.at(arg5_str));
    }
    else
    {
        try
        {
            arg5_val = std::stod(arg5_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg5_name + " for " + math_func_name + ". '" + arg5_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg6_str))
    {
        arg6_val = double_vars.at(arg6_str);
    }
    else if (int_vars.count(arg6_str))
    {
        arg6_val = static_cast<long long>(int_vars.at(arg6_str));
    }
    else
    {
        try
        {
            arg6_val = std::stod(arg6_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg6_name + " for " + math_func_name + ". '" + arg6_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg7_str))
    {
        arg7_val = double_vars.at(arg7_str);
    }
    else if (int_vars.count(arg7_str))
    {
        arg7_val = static_cast<long long>(int_vars.at(arg7_str));
    }
    else
    {
        try
        {
            arg7_val = std::stod(arg7_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg7_name + " for " + math_func_name + ". '" + arg7_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    return true;
}

inline bool math_arg_7_double(std::map<std::string, double> &double_vars,
                              const std::map<std::string, int> &int_vars,
                              const std::string &arg1_str,
                              const std::string &arg2_str,
                              const std::string &arg3_str,
                              const std::string &arg4_str,
                              const std::string &arg5_str,
                              const std::string &arg6_str,
                              const std::string &arg7_str,
                              double &arg1_val,
                              double &arg2_val,
                              double &arg3_val,
                              double &arg4_val,
                              double &arg5_val,
                              double &arg6_val,
                              double &arg7_val,
                              int line_num,
                              std::string &result_text,
                              Glib::RefPtr<Gtk::TextBuffer> buffer,
                              const std::string &math_func_name,
                              const std::string &arg1_name,
                              const std::string &arg2_name,
                              const std::string &arg3_name,
                              const std::string &arg4_name,
                              const std::string &arg5_name,
                              const std::string &arg6_name,
                              const std::string &arg7_name)
{
    if (double_vars.count(arg1_str))
    {
        arg1_val = double_vars.at(arg1_str);
    }
    else if (int_vars.count(arg1_str))
    {
        arg1_val = static_cast<long long>(int_vars.at(arg1_str));
    }
    else
    {
        try
        {
            arg1_val = std::stod(arg1_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg1_name + " for " + math_func_name + ". '" + arg1_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg2_str))
    {
        arg2_val = double_vars.at(arg2_str);
    }
    else if (int_vars.count(arg2_str))
    {
        arg2_val = static_cast<long long>(int_vars.at(arg2_str));
    }
    else
    {
        try
        {
            arg2_val = std::stod(arg2_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg2_name + " for " + math_func_name + ". '" + arg2_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg3_str))
    {
        arg3_val = double_vars.at(arg3_str);
    }
    else if (int_vars.count(arg3_str))
    {
        arg3_val = static_cast<long long>(int_vars.at(arg3_str));
    }
    else
    {
        try
        {
            arg3_val = std::stod(arg3_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg3_name + " for " + math_func_name + ". '" + arg3_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg4_str))
    {
        arg4_val = double_vars.at(arg4_str);
    }
    else if (int_vars.count(arg4_str))
    {
        arg4_val = static_cast<long long>(int_vars.at(arg4_str));
    }
    else
    {
        try
        {
            arg4_val = std::stod(arg4_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg4_name + " for " + math_func_name + ". '" + arg4_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg5_str))
    {
        arg5_val = double_vars.at(arg5_str);
    }
    else if (int_vars.count(arg5_str))
    {
        arg5_val = static_cast<long long>(int_vars.at(arg5_str));
    }
    else
    {
        try
        {
            arg5_val = std::stod(arg5_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg5_name + " for " + math_func_name + ". '" + arg5_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg6_str))
    {
        arg6_val = double_vars.at(arg6_str);
    }
    else if (int_vars.count(arg6_str))
    {
        arg6_val = static_cast<long long>(int_vars.at(arg6_str));
    }
    else
    {
        try
        {
            arg6_val = std::stod(arg6_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg6_name + " for " + math_func_name + ". '" + arg6_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg7_str))
    {
        arg7_val = double_vars.at(arg7_str);
    }
    else if (int_vars.count(arg7_str))
    {
        arg7_val = static_cast<long long>(int_vars.at(arg7_str));
    }
    else
    {
        try
        {
            arg7_val = std::stod(arg7_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg7_name + " for " + math_func_name + ". '" + arg7_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    return true;
}

inline bool math_arg_8(std::map<std::string, double> &double_vars, const std::map<std::string, int> &int_vars, const std::string &arg1_str, const std::string &arg2_str, const std::string &arg3_str, const std::string &arg4_str, const std::string &arg5_str, const std::string &arg6_str, const std::string &arg7_str, const std::string &arg8_str, long long &arg1_val, long long &arg2_val, long long &arg3_val, long long &arg4_val, long long &arg5_val, long long &arg6_val, long long &arg7_val, long long &arg8_val, long long &f_val, int line_num, std::string &result_text, Glib::RefPtr<Gtk::TextBuffer> buffer, const std::string &math_func_name, const std::string &arg1_name, const std::string &arg2_name, const std::string &arg3_name, const std::string &arg4_name, const std::string &arg5_name, const std::string &arg6_name, const std::string &arg7_name, const std::string &arg8_name, const std::string &arg9_name)
{
    if (double_vars.count(arg1_str))
    {
        arg1_val = double_vars.at(arg1_str);
    }
    else if (int_vars.count(arg1_str))
    {
        arg1_val = static_cast<long long>(int_vars.at(arg1_str));
    }
    else
    {
        try
        {
            arg1_val = std::stod(arg1_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg1_name + " for " + math_func_name + ". '" + arg1_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg2_str))
    {
        arg2_val = double_vars.at(arg2_str);
    }
    else if (int_vars.count(arg2_str))
    {
        arg2_val = static_cast<long long>(int_vars.at(arg2_str));
    }
    else
    {
        try
        {
            arg2_val = std::stod(arg2_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg2_name + " for " + math_func_name + ". '" + arg2_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg3_str))
    {
        arg3_val = double_vars.at(arg3_str);
    }
    else if (int_vars.count(arg3_str))
    {
        arg3_val = static_cast<long long>(int_vars.at(arg3_str));
    }
    else
    {
        try
        {
            arg3_val = std::stod(arg3_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg3_name + " for " + math_func_name + ". '" + arg3_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg4_str))
    {
        arg4_val = double_vars.at(arg4_str);
    }
    else if (int_vars.count(arg4_str))
    {
        arg4_val = static_cast<long long>(int_vars.at(arg4_str));
    }
    else
    {
        try
        {
            arg4_val = std::stod(arg4_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg4_name + " for " + math_func_name + ". '" + arg4_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg5_str))
    {
        arg5_val = double_vars.at(arg5_str);
    }
    else if (int_vars.count(arg5_str))
    {
        arg5_val = static_cast<long long>(int_vars.at(arg5_str));
    }
    else
    {
        try
        {
            arg5_val = std::stod(arg5_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg5_name + " for " + math_func_name + ". '" + arg5_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg6_str))
    {
        arg6_val = double_vars.at(arg6_str);
    }
    else if (int_vars.count(arg6_str))
    {
        arg6_val = static_cast<long long>(int_vars.at(arg6_str));
    }
    else
    {
        try
        {
            arg6_val = std::stod(arg6_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg6_name + " for " + math_func_name + ". '" + arg6_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg7_str))
    {
        arg7_val = double_vars.at(arg7_str);
    }
    else if (int_vars.count(arg7_str))
    {
        arg7_val = static_cast<long long>(int_vars.at(arg7_str));
    }
    else
    {
        try
        {
            arg7_val = std::stod(arg7_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg7_name + " for " + math_func_name + ". '" + arg7_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg8_str))
    {
        arg8_val = double_vars.at(arg8_str);
    }
    else if (int_vars.count(arg8_str))
    {
        arg8_val = static_cast<long long>(int_vars.at(arg8_str));
    }
    else
    {
        try
        {
            arg8_val = std::stod(arg8_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg8_name + " for " + math_func_name + ". '" + arg8_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    return true;
}

inline bool math_arg_8_double(std::map<std::string, double> &double_vars,
                              const std::map<std::string, int> &int_vars,
                              const std::string &arg1_str,
                              const std::string &arg2_str,
                              const std::string &arg3_str,
                              const std::string &arg4_str,
                              const std::string &arg5_str,
                              const std::string &arg6_str,
                              const std::string &arg7_str,
                              const std::string &arg8_str,
                              double &arg1_val,
                              double &arg2_val,
                              double &arg3_val,
                              double &arg4_val,
                              double &arg5_val,
                              double &arg6_val,
                              double &arg7_val,
                              double &arg8_val,
                              int line_num,
                              std::string &result_text,
                              Glib::RefPtr<Gtk::TextBuffer> buffer,
                              const std::string &math_func_name,
                              const std::string &arg1_name,
                              const std::string &arg2_name,
                              const std::string &arg3_name,
                              const std::string &arg4_name,
                              const std::string &arg5_name,
                              const std::string &arg6_name,
                              const std::string &arg7_name,
                              const std::string &arg8_name)
{
    if (double_vars.count(arg1_str))
    {
        arg1_val = double_vars.at(arg1_str);
    }
    else if (int_vars.count(arg1_str))
    {
        arg1_val = static_cast<long long>(int_vars.at(arg1_str));
    }
    else
    {
        try
        {
            arg1_val = std::stod(arg1_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg1_name + " for " + math_func_name + ". '" + arg1_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg2_str))
    {
        arg2_val = double_vars.at(arg2_str);
    }
    else if (int_vars.count(arg2_str))
    {
        arg2_val = static_cast<long long>(int_vars.at(arg2_str));
    }
    else
    {
        try
        {
            arg2_val = std::stod(arg2_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg2_name + " for " + math_func_name + ". '" + arg2_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg3_str))
    {
        arg3_val = double_vars.at(arg3_str);
    }
    else if (int_vars.count(arg3_str))
    {
        arg3_val = static_cast<long long>(int_vars.at(arg3_str));
    }
    else
    {
        try
        {
            arg3_val = std::stod(arg3_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg3_name + " for " + math_func_name + ". '" + arg3_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg4_str))
    {
        arg4_val = double_vars.at(arg4_str);
    }
    else if (int_vars.count(arg4_str))
    {
        arg4_val = static_cast<long long>(int_vars.at(arg4_str));
    }
    else
    {
        try
        {
            arg4_val = std::stod(arg4_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg4_name + " for " + math_func_name + ". '" + arg4_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg5_str))
    {
        arg5_val = double_vars.at(arg5_str);
    }
    else if (int_vars.count(arg5_str))
    {
        arg5_val = static_cast<long long>(int_vars.at(arg5_str));
    }
    else
    {
        try
        {
            arg5_val = std::stod(arg5_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg5_name + " for " + math_func_name + ". '" + arg5_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg6_str))
    {
        arg6_val = double_vars.at(arg6_str);
    }
    else if (int_vars.count(arg6_str))
    {
        arg6_val = static_cast<long long>(int_vars.at(arg6_str));
    }
    else
    {
        try
        {
            arg6_val = std::stod(arg6_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg6_name + " for " + math_func_name + ". '" + arg6_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg7_str))
    {
        arg7_val = double_vars.at(arg7_str);
    }
    else if (int_vars.count(arg7_str))
    {
        arg7_val = static_cast<long long>(int_vars.at(arg7_str));
    }
    else
    {
        try
        {
            arg7_val = std::stod(arg7_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg7_name + " for " + math_func_name + ". '" + arg7_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg8_str))
    {
        arg8_val = double_vars.at(arg8_str);
    }
    else if (int_vars.count(arg8_str))
    {
        arg8_val = static_cast<long long>(int_vars.at(arg8_str));
    }
    else
    {
        try
        {
            arg8_val = std::stod(arg8_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg8_name + " for " + math_func_name + ". '" + arg8_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    return true;
}

inline bool math_arg_9(std::map<std::string, double> &double_vars,
                       const std::map<std::string, int> &int_vars,
                       const std::string &arg1_str,
                       const std::string &arg2_str,
                       const std::string &arg3_str,
                       const std::string &arg4_str,
                       const std::string &arg5_str,
                       const std::string &arg6_str,
                       const std::string &arg7_str,
                       const std::string &arg8_str,
                       const std::string &arg9_str,
                       long long &arg1_val,
                       long long &arg2_val,
                       long long &arg3_val,
                       long long &arg4_val,
                       long long &arg5_val,
                       long long &arg6_val,
                       long long &arg7_val,
                       long long &arg8_val,
                       long long &arg9_val,
                       int line_num,
                       std::string &result_text,
                       Glib::RefPtr<Gtk::TextBuffer> buffer,
                       const std::string &math_func_name,
                       const std::string &arg1_name,
                       const std::string &arg2_name,
                       const std::string &arg3_name,
                       const std::string &arg4_name,
                       const std::string &arg5_name,
                       const std::string &arg6_name,
                       const std::string &arg7_name,
                       const std::string &arg8_name,
                       const std::string &arg9_name)
{
    if (double_vars.count(arg1_str))
    {
        arg1_val = double_vars.at(arg1_str);
    }
    else if (int_vars.count(arg1_str))
    {
        arg1_val = static_cast<long long>(int_vars.at(arg1_str));
    }
    else
    {
        try
        {
            arg1_val = std::stod(arg1_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg1_name + " for " + math_func_name + ". '" + arg1_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg2_str))
    {
        arg2_val = double_vars.at(arg2_str);
    }
    else if (int_vars.count(arg2_str))
    {
        arg2_val = static_cast<long long>(int_vars.at(arg2_str));
    }
    else
    {
        try
        {
            arg2_val = std::stod(arg2_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg2_name + " for " + math_func_name + ". '" + arg2_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg3_str))
    {
        arg3_val = double_vars.at(arg3_str);
    }
    else if (int_vars.count(arg3_str))
    {
        arg3_val = static_cast<long long>(int_vars.at(arg3_str));
    }
    else
    {
        try
        {
            arg3_val = std::stod(arg3_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg3_name + " for " + math_func_name + ". '" + arg3_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg4_str))
    {
        arg4_val = double_vars.at(arg4_str);
    }
    else if (int_vars.count(arg4_str))
    {
        arg4_val = static_cast<long long>(int_vars.at(arg4_str));
    }
    else
    {
        try
        {
            arg4_val = std::stod(arg4_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg4_name + " for " + math_func_name + ". '" + arg4_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg5_str))
    {
        arg5_val = double_vars.at(arg5_str);
    }
    else if (int_vars.count(arg5_str))
    {
        arg5_val = static_cast<long long>(int_vars.at(arg5_str));
    }
    else
    {
        try
        {
            arg5_val = std::stod(arg5_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg5_name + " for " + math_func_name + ". '" + arg5_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg6_str))
    {
        arg6_val = double_vars.at(arg6_str);
    }
    else if (int_vars.count(arg6_str))
    {
        arg6_val = static_cast<long long>(int_vars.at(arg6_str));
    }
    else
    {
        try
        {
            arg6_val = std::stod(arg6_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg6_name + " for " + math_func_name + ". '" + arg6_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg7_str))
    {
        arg7_val = double_vars.at(arg7_str);
    }
    else if (int_vars.count(arg7_str))
    {
        arg7_val = static_cast<long long>(int_vars.at(arg7_str));
    }
    else
    {
        try
        {
            arg7_val = std::stod(arg7_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg7_name + " for " + math_func_name + ". '" + arg7_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg8_str))
    {
        arg8_val = double_vars.at(arg8_str);
    }
    else if (int_vars.count(arg8_str))
    {
        arg8_val = static_cast<long long>(int_vars.at(arg8_str));
    }
    else
    {
        try
        {
            arg8_val = std::stod(arg8_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg8_name + " for " + math_func_name + ". '" + arg8_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg9_str))
    {
        arg9_val = double_vars.at(arg9_str);
    }
    else if (int_vars.count(arg9_str))
    {
        arg9_val = static_cast<long long>(int_vars.at(arg9_str));
    }
    else
    {
        try
        {
            arg9_val = std::stod(arg9_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg9_name + " for " + math_func_name + ". '" + arg9_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    return true;
}

inline bool math_arg_10(std::map<std::string, double> &double_vars, const std::map<std::string, int> &int_vars, const std::string &arg1_str, const std::string &arg2_str, const std::string &arg3_str, const std::string &arg4_str, const std::string &arg5_str, const std::string &arg6_str, const std::string &arg7_str, const std::string &arg8_str, const std::string &arg9_str, const std::string &arg10_str, long long &arg1_val, long long &arg2_val, long long &arg3_val, long long &arg4_val, long long &arg5_val, long long &arg6_val, long long &arg7_val, long long &arg8_val, long long &arg9_val, long long &arg10_val, int line_num, std::string &result_text, Glib::RefPtr<Gtk::TextBuffer> buffer, const std::string &math_func_name, const std::string &arg1_name, const std::string &arg2_name, const std::string &arg3_name, const std::string &arg4_name, const std::string &arg5_name, const std::string &arg6_name, const std::string &arg7_name, const std::string &arg8_name, const std::string &arg9_name, const std::string &arg10_name)
{
    if (double_vars.count(arg1_str))
    {
        arg1_val = double_vars.at(arg1_str);
    }
    else if (int_vars.count(arg1_str))
    {
        arg1_val = static_cast<long long>(int_vars.at(arg1_str));
    }
    else
    {
        try
        {
            arg1_val = std::stod(arg1_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg1_name + " for " + math_func_name + ". '" + arg1_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg2_str))
    {
        arg2_val = double_vars.at(arg2_str);
    }
    else if (int_vars.count(arg2_str))
    {
        arg2_val = static_cast<long long>(int_vars.at(arg2_str));
    }
    else
    {
        try
        {
            arg2_val = std::stod(arg2_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg2_name + " for " + math_func_name + ". '" + arg2_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg3_str))
    {
        arg3_val = double_vars.at(arg3_str);
    }
    else if (int_vars.count(arg3_str))
    {
        arg3_val = static_cast<long long>(int_vars.at(arg3_str));
    }
    else
    {
        try
        {
            arg3_val = std::stod(arg3_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg3_name + " for " + math_func_name + ". '" + arg3_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg4_str))
    {
        arg4_val = double_vars.at(arg4_str);
    }
    else if (int_vars.count(arg4_str))
    {
        arg4_val = static_cast<long long>(int_vars.at(arg4_str));
    }
    else
    {
        try
        {
            arg4_val = std::stod(arg4_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg4_name + " for " + math_func_name + ". '" + arg4_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg5_str))
    {
        arg5_val = double_vars.at(arg5_str);
    }
    else if (int_vars.count(arg5_str))
    {
        arg5_val = static_cast<long long>(int_vars.at(arg5_str));
    }
    else
    {
        try
        {
            arg5_val = std::stod(arg5_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg5_name + " for " + math_func_name + ". '" + arg5_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg6_str))
    {
        arg6_val = double_vars.at(arg6_str);
    }
    else if (int_vars.count(arg6_str))
    {
        arg6_val = static_cast<long long>(int_vars.at(arg6_str));
    }
    else
    {
        try
        {
            arg6_val = std::stod(arg6_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg6_name + " for " + math_func_name + ". '" + arg6_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg7_str))
    {
        arg7_val = double_vars.at(arg7_str);
    }
    else if (int_vars.count(arg7_str))
    {
        arg7_val = static_cast<long long>(int_vars.at(arg7_str));
    }
    else
    {
        try
        {
            arg7_val = std::stod(arg7_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg7_name + " for " + math_func_name + ". '" + arg7_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg8_str))
    {
        arg8_val = double_vars.at(arg8_str);
    }
    else if (int_vars.count(arg8_str))
    {
        arg8_val = static_cast<long long>(int_vars.at(arg8_str));
    }
    else
    {
        try
        {
            arg8_val = std::stod(arg8_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg8_name + " for " + math_func_name + ". '" + arg8_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg9_str))
    {
        arg9_val = double_vars.at(arg9_str);
    }
    else if (int_vars.count(arg9_str))
    {
        arg9_val = static_cast<long long>(int_vars.at(arg9_str));
    }
    else
    {
        try
        {
            arg9_val = std::stod(arg9_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg9_name + " for " + math_func_name + ". '" + arg9_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg10_str))
    {
        arg10_val = double_vars.at(arg10_str);
    }
    else if (int_vars.count(arg10_str))
    {
        arg10_val = static_cast<long long>(int_vars.at(arg10_str));
    }
    else
    {
        try
        {
            arg10_val = std::stod(arg10_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg10_name + " for " + math_func_name + ". '" + arg10_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    return true;
}

inline bool math_arg_10_double(std::map<std::string, double> &double_vars, const std::map<std::string, int> &int_vars, const std::string &arg1_str, const std::string &arg2_str, const std::string &arg3_str, const std::string &arg4_str, const std::string &arg5_str, const std::string &arg6_str, const std::string &arg7_str, const std::string &arg8_str, const std::string &arg9_str, const std::string &arg10_str, double &arg1_val, double &arg2_val, double &arg3_val, double &arg4_val, double &arg5_val, double &arg6_val, double &arg7_val, double &arg8_val, double &arg9_val, double &arg10_val, int line_num, std::string &result_text, Glib::RefPtr<Gtk::TextBuffer> buffer, const std::string &math_func_name, const std::string &arg1_name, const std::string &arg2_name, const std::string &arg3_name, const std::string &arg4_name, const std::string &arg5_name, const std::string &arg6_name, const std::string &arg7_name, const std::string &arg8_name, const std::string &arg9_name, const std::string &arg10_name)
{
    if (double_vars.count(arg1_str))
    {
        arg1_val = double_vars.at(arg1_str);
    }
    else if (int_vars.count(arg1_str))
    {
        arg1_val = static_cast<long long>(int_vars.at(arg1_str));
    }
    else
    {
        try
        {
            arg1_val = std::stod(arg1_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg1_name + " for " + math_func_name + ". '" + arg1_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg2_str))
    {
        arg2_val = double_vars.at(arg2_str);
    }
    else if (int_vars.count(arg2_str))
    {
        arg2_val = static_cast<long long>(int_vars.at(arg2_str));
    }
    else
    {
        try
        {
            arg2_val = std::stod(arg2_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg2_name + " for " + math_func_name + ". '" + arg2_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg3_str))
    {
        arg3_val = double_vars.at(arg3_str);
    }
    else if (int_vars.count(arg3_str))
    {
        arg3_val = static_cast<long long>(int_vars.at(arg3_str));
    }
    else
    {
        try
        {
            arg3_val = std::stod(arg3_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg3_name + " for " + math_func_name + ". '" + arg3_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg4_str))
    {
        arg4_val = double_vars.at(arg4_str);
    }
    else if (int_vars.count(arg4_str))
    {
        arg4_val = static_cast<long long>(int_vars.at(arg4_str));
    }
    else
    {
        try
        {
            arg4_val = std::stod(arg4_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg4_name + " for " + math_func_name + ". '" + arg4_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg5_str))
    {
        arg5_val = double_vars.at(arg5_str);
    }
    else if (int_vars.count(arg5_str))
    {
        arg5_val = static_cast<long long>(int_vars.at(arg5_str));
    }
    else
    {
        try
        {
            arg5_val = std::stod(arg5_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg5_name + " for " + math_func_name + ". '" + arg5_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg6_str))
    {
        arg6_val = double_vars.at(arg6_str);
    }
    else if (int_vars.count(arg6_str))
    {
        arg6_val = static_cast<long long>(int_vars.at(arg6_str));
    }
    else
    {
        try
        {
            arg6_val = std::stod(arg6_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg6_name + " for " + math_func_name + ". '" + arg6_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg7_str))
    {
        arg7_val = double_vars.at(arg7_str);
    }
    else if (int_vars.count(arg7_str))
    {
        arg7_val = static_cast<long long>(int_vars.at(arg7_str));
    }
    else
    {
        try
        {
            arg7_val = std::stod(arg7_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg7_name + " for " + math_func_name + ". '" + arg7_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg8_str))
    {
        arg8_val = double_vars.at(arg8_str);
    }
    else if (int_vars.count(arg8_str))
    {
        arg8_val = static_cast<long long>(int_vars.at(arg8_str));
    }
    else
    {
        try
        {
            arg8_val = std::stod(arg8_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg8_name + " for " + math_func_name + ". '" + arg8_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg9_str))
    {
        arg9_val = double_vars.at(arg9_str);
    }
    else if (int_vars.count(arg9_str))
    {
        arg9_val = static_cast<long long>(int_vars.at(arg9_str));
    }
    else
    {
        try
        {
            arg9_val = std::stod(arg9_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg9_name + " for " + math_func_name + ". '" + arg9_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    if (double_vars.count(arg10_str))
    {
        arg10_val = double_vars.at(arg10_str);
    }
    else if (int_vars.count(arg10_str))
    {
        arg10_val = static_cast<long long>(int_vars.at(arg10_str));
    }
    else
    {
        try
        {
            arg10_val = std::stod(arg10_str);
        }
        catch (const std::invalid_argument &)
        {
            result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + arg10_name + " for " + math_func_name + ". '" + arg10_str + "' is not a number or a defined variable.");
            ErrorLogic::highlight_line(buffer, line_num);
            return false;
        }
    }

    return true;
}

#endif // MATHEMATICSCOUNTER_HPP