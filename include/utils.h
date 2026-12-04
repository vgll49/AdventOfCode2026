#pragma once

#include <fstream>
#include <vector>
#include <iostream>
#include <string>
#include <algorithm>



inline std::vector<int> readNumbers(const std::string& path) {
    std::vector<int> tmp;

    std::cout << "read nums called" << std::endl;

    std::ifstream f(path);

    std::string line;

    if(!f.is_open())
    {
        std::cerr << "Could not open file: " << path << '\n';
        return {};
    }

    while(getline(f, line))
    {
        tmp.push_back(std::stoi(line));
        std::cout << line << std::endl;
    }
    
    return tmp;
}

inline std::string readText(const std::string& path) {
    
    std::ifstream f(path);
    
    if(!f.is_open())
    {
        std::cerr << "Could not open file: " << path << '\n';
        return {};
    }
    
    std::istreambuf_iterator<char>it{f}, end;
    std::string tmp{it, end};

    return tmp;
}

inline std::string readTextNoNewline(const std::string& path) {
    
    std::ifstream f(path);
    
    if(!f.is_open())
    {
        std::cerr << "Could not open file: " << path << '\n';
        return {};
    }

    std::string tmp;
    
    std::string line;

    while (std::getline(f, line))
    {
        tmp += line;
    }

    return tmp;
}

inline std::vector<std::string> readTextWithNewline(const std::string& path) {
    std::vector<std::string> lines;

    std::ifstream f(path);

    if (!f.is_open()) {
        std::cerr << "Could not open file: " << path << '\n';
        return {};
    }

    std::string line;

    while (std::getline(f, line)) {
        lines.push_back(line);
    }

    return lines;
}