#include <iostream>
#include "utils.h"
#include <string>
#include <unordered_map>
#include <queue>
#include <vector>
#include <cstddef>

struct Coord {
    int x;
    int y;
};

Coord calculate_coords(
    const std::string& instruction,
    const std::unordered_map<std::string, std::vector<std::string>>& relevant_instructions)
{
    Coord coord{};

    if (const std::size_t pos_at = instruction.find("at");
        pos_at != std::string::npos)
    {
        const std::size_t delimiter = instruction.find(",");

        const std::size_t x_str_start = pos_at + 3;
        const std::size_t x_str_size = delimiter - x_str_start;

        const int x = std::stoi(instruction.substr(x_str_start, x_str_size));
        const int y = std::stoi(instruction.substr(delimiter + 1));

        coord = Coord{x, y};
    }

    else if (const std::size_t from_keyword_pos = instruction.find("from");
             from_keyword_pos != std::string::npos)
    {
        // get other relevant coordinate key
        const std::size_t from_key_start = from_keyword_pos + 5;
        const std::string from_key = instruction.substr(from_key_start);

        // get from coordinate
        const Coord from_coord =
            calculate_coords(relevant_instructions.at(from_key)[0], relevant_instructions);

        // extract offset from instruction
        const std::size_t delimiter = instruction.find(",");

        const std::size_t x_offset_start = instruction.find("is") + 2;
        const std::size_t x_offset_size = delimiter - x_offset_start;

        const int x_offset =
            std::stoi(instruction.substr(x_offset_start, x_offset_size));

        const std::size_t y_offset_start = delimiter + 1;
        const std::size_t y_offset_size =
            from_keyword_pos - y_offset_start - 1;

        const int y_offset =
            std::stoi(instruction.substr(y_offset_start, y_offset_size));

        // calculate from offset
        const int x = from_coord.x + x_offset;
        const int y = from_coord.y + y_offset;

        coord = Coord{x, y};
    }

    else if (const std::size_t between_pos = instruction.find("between");
             between_pos != std::string::npos)
    {
        // first key
        const std::size_t first_key_start = between_pos + 8;
        const std::size_t and_pos = instruction.find("and");
        const std::size_t first_key_end = and_pos - 1;

        const std::size_t first_key_size =
            first_key_end - first_key_start;

        const std::string first_key =
            instruction.substr(first_key_start, first_key_size);

        // second key
        const std::size_t second_key_start = and_pos + 4;
        const std::string second_key =
            instruction.substr(second_key_start);

        // calculate coords
        const Coord first_coords =
            calculate_coords(relevant_instructions.at(first_key)[0], relevant_instructions);

        const Coord second_coords =
            calculate_coords(relevant_instructions.at(second_key)[0], relevant_instructions);

        coord = Coord{
            (second_coords.x - first_coords.x) / 2 + first_coords.x,
            (second_coords.y - first_coords.y) / 2 + first_coords.y
        };
    }

    return coord;
}

int main()
{
    std::cout << "🎄Hello Day 07🎄" << '\n';

    std::vector<std::string> example_input = readTextWithNewline("inputs/day_07_example_input.txt");
    std::vector<std::string> real_input = readTextWithNewline("inputs/day_07_input.txt");

    std::vector<std::string> input = real_input;

    std::unordered_map<std::string, std::vector<std::string>> candidates{};

    for(const auto& instr : input)
    {
        // first whitespace, always after key
        size_t pos = instr.find(" "); 

        std::string key = instr.substr(0, pos);
        std::string value = instr.substr(pos+1);
            
        candidates[key].push_back(value);
    }

   
    std::unordered_map<std::string, std::vector<std::string>> relevant_instructions{};

    std::queue<std::string> q;

    q.push("SHOVEL");

    // fill the map only with instructions that are relevant to find the shovel's coords
    while(!q.empty())
    {   

        std::string curr_instr_key = q.front();
        const auto& curr_instr_values = candidates.at(curr_instr_key);

        q.pop();

        // push current 
        relevant_instructions[curr_instr_key] = curr_instr_values;
        
        // from the input it's possible to have multiple instructions to get a keys (point in the input) coordinates
        for(const auto& val : curr_instr_values)
        {
            if(val.find("at") != std::string::npos)
            {
                // only one key in instruction, next iteration
                continue;            
            }

            if(val.find("from") != std::string::npos)
            {

                // get other relevant coordinate from string 
                int pos = val.find("from") + 5; // from is 4 chars + 1 whitespace

                std::string key_second = val.substr(pos);

                q.push(key_second);
            }
            
            if(val.find("between") != std::string::npos)
            {

                // pre between
                int pos_first_start = val.find("between")+8;
                int pos_first_end = val.find("and")-1;

                int size_first = pos_first_end - pos_first_start;
                
                std::string key_before = val.substr(pos_first_start, size_first);

                q.push(key_before);
                
                // post betweeen
                int pos_second_start = pos_first_end+5; //_and_ (5 characters after the end of the first)

                std::string key_after = val.substr(pos_second_start);
                
                q.push(key_after);
            }

            
        }
    }

    // i noticed that there are never two relevant instruction inside the same key, so i just use [0] for every recursive call
    Coord shovel = calculate_coords(relevant_instructions["SHOVEL"][0], relevant_instructions);

    std::cout << "The shovel is at: " << shovel.x << ',' << shovel.y << '\n';
}