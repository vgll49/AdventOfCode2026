#include <iostream>
#include <utils.h>
#include <set>

int main()
{

    std::vector<std::string> input = readTextWithNewline("inputs/day_04_input.txt");

    // usage for part two
    std::string no_newline = readTextNoNewline("inputs/day_04_input.txt");
    std::vector<std::string> input_no_newlines;
    input_no_newlines.push_back(no_newline);
    
    int instructions = 0;

    for(const auto& line : input_no_newlines)
    {
        std::set<char> unique_chars;
        std::vector<std::pair<char, size_t>> positions;


        // get unique symbols and pair of (symbol, index) for this line
        for (size_t i = 0; i < line.length(); i++)
        {   
            std::cout << i << ": " << line[i] << std::endl;
            if(line[i] != '?')
            {  
                positions.push_back({line[i], i});
                unique_chars.insert(line[i]);
                
            }
        }

        std::cout << "unique chars in this line:" << unique_chars.size() << std::endl;

        if(unique_chars.size() <= 1)
        {
            instructions++;
        } 
        else
        {
            // std::cout << "Pair: " << std::endl;
            // std::cout << "min size: " << unique_chars.size() << std::endl;
            // std::cout << "max size: " << line.size() << std::endl; 
            
            for(int n = unique_chars.size(); n <= line.size(); n++)
            {
                bool is_valid  = true;
                for (const auto& p : positions)
                {
                    // std::cout << p.first << " at " << p.second << std::endl;

                    int index = p.second;

                    while(index < line.size())
                    {
                        if(p.first != line[index] && line[index] != '?')
                        {
                            
                            // std::cout << "char needed in line: " << p.first << std::endl;
                            // std::cout << "actual char: " << line[index] << std::endl;
                            // std::cout << "index: " << index << std::endl;

                            is_valid = false;
                            break;
                        }
                        index += n;
                    }

                    if (!is_valid)
                    {
                        break;
                    }
                        
                }
                if(is_valid) 
                {
                    // std::cout << "instructions added: " << n << std::endl;
                    instructions += n;
                    break;
                }
            }
        }
    }

    std::cout << "number of instructions: " << instructions << std::endl;
    
}
