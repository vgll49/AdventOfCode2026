#pragma once

#include <fstream>
#include <vector>
#include <iostream>
#include <string>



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