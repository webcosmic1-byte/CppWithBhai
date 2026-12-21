#pragma once
#include <string>

struct Export {
    std::string body;
    std::string mime;
    std::string filename;
};

// fmt: txt | md | html | pdf | svg
Export exportAs(const std::string& fmt,
                const std::string& title,
                const std::string& text);
                
