#pragma once

#include <string>
#include <vector>

struct ParsedClass
{
    std::string name;
    std::string baseClass;
    bool isInterface = false;
    std::vector<std::string> members;
};

std::vector<ParsedClass> parseCppWithYaccLex(const std::string &filePath);
