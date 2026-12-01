#include <iostream>
#include "utils.h"
#include <unordered_map>
#include <algorithm>

int main() 
{
    std::vector<int> numbers =  readNumbers("inputs/day_01_input.txt");
    std::cout << "Hello Advent" << std::endl;

    // get three most ids in the list

    std::unordered_map<int, int> counts;

    for(const int& num : numbers)
    {
        counts[num]++;

        std::cout << counts[num] << std::endl;
    }

    std::vector<std::pair<int, int>> entries;

    for (const auto& entry : counts)
    {
        entries.push_back(entry);
    }

    std::sort(entries.begin(), entries.end(),
        [](const auto& a, const auto& b)
        {
            return a.second > b.second;
        });
    
    int puzzle_one = entries[0].first * entries[1].first * entries[2].first;

    std::cout << "The puzzles solution of part one is: " << puzzle_one << std::endl;
    
    // just shifting this on my own in a loop would have been more efficient, but i wanted to play with some STL Containers
    
    // --- PART TWO --- 

    int last_index = entries.size() -1;
    
    int puzzle_two = entries[last_index].first * entries[last_index-1].first * entries[last_index-2].first;
    
    std::cout << "The puzzles solution of part one is: " << puzzle_two << std::endl;

}