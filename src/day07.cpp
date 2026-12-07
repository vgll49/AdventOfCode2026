#include <iostream>
#include "utils.h"
#include <string>
#include <sstream>
#include <unordered_map>

int main()
{
    std::cout << "🎄Hello Day 07🎄" << '\n';

    std::vector<std::string> example_input = readTextWithNewline("inputs/day_07_example_input.txt");
    std::vector<std::string> real_input = readTextWithNewline("inputs/day_07_input.txt");

    std::vector<std::string> input = real_input;

    std::unordered_map<std::string, std::string> candidates{};
    std::string token;


    for(const auto& instr : example_input)
    {
        size_t pos = instr.find(" "); 

        std::string key = instr.substr(0, pos);
        std::string value = instr.substr(pos+1);

        inst_map[key] = value;
    }

    for (auto [key, val] : candidates) {
        std::cout << key << " -> " << val << '\n';
    }

    std::string shovel;

    for(const auto& inst : input)
    {  
        if(inst.find("SHOVEL") != std::string::npos)
        {
            shovel = inst;
        }
    }

    std::cout << shovel << '\n';

    // from the shovel instruction get only the relevant instructions

    // 2 Kinds of instructions
    // 1. at x,y
    // 2. between

    std::unordered_map<std::string, std::string> relevant_instructions{};
    bool isFirst = false;

    while(!isFirst)
    {
        // 1. extract from shovel
        // actually push this in a map? 
    }

    /*
    A is at 10606,13707
    B is +17,-161 from A
    C is -91,+60 from D
    E is at 10379,13888
    G is +0,-0 from H
    SHOVEL is between F and C
    F is at 9960,13817
    D is between E and B
    SHOVEL is between F and C
    
    */
    

}