#ifndef UCHARTOSTRINGMATCH_HPP
#define UCHARTOSTRINGMATCH_HPP

#include <string>
#include <regex>
#include <vector>
#include <map>

#include "../../ErrorLogic.hpp"
#include "../../ErrorMessages/Messages.hpp"

inline char* UCharToStringMatch(const std::map<std::string, std::string> &str_vars, int idx, std::smatch match)
{
    const std::string path_name = match[idx].str();
    const auto path = str_vars.find(path_name);
    WRITABLE writable_path(path->second.begin(), path->second.end());
    writable_path.push_back('\0');

    return 0;
}

inline unsigned char* PUCharToStringMatch(const std::map<std::string, std::string> &str_vars, int idx, std::smatch match)
{
    const std::string path_name = match[idx].str();
    const auto path = str_vars.find(path_name);
    WRITABLE writable_path(path->second.begin(), path->second.end());
    writable_path.push_back('\0');

    return 0;
}

#endif // UCHARTOSTRINGMATCH_HPP