#ifndef STRINGTOPCHAR_HPP
#define STRINGTOPCHAR_HPP

#include <windows.h>

#include <iostream>
#include <vector>

namespace StringToPChar
{
    inline void StringToPCharReadOnly(const char* str)
    {
        std::cout << str << std::endl;
    }

    inline PCHAR StringToPCharDynamic(const std::string &str, std::vector<char> &buffer)
    {
        buffer.assign(str.begin(), str.end());
        buffer.push_back('\0');

        return buffer.data();
    }

    inline PCHAR StringToPChar(const std::string &str)
    {
        PCHAR pChar = new char[str.length() + 1];
        strcpy(pChar, str.c_str());

        return pChar;
    }
}

#endif // STRINGTOPCHAR_HPP