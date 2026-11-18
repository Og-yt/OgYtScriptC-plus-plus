#ifndef STRINGTOINTMATCH_HPP
#define STRINGTOINTMATCH_HPP

#include <regex>

inline int StringToIntMatch(std::smatch match, int idx)
{
    return std::stoi(match[idx]);
}

#endif // STRINGTOINTMATCH_HPP