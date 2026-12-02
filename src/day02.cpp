#include <iostream>
#include "utils.h"


constexpr int WAYPOINT_COUNT = 6;
char waypoints[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

void calculate_distance(int& distance, int& key, const std::string& instructions) {
    for(std::size_t i = 0; i < instructions.length(); i++)
    {

        int curr_count = 0;

        for (int j = 0; j < 6; j++)
        {

            key = (key + 1) % WAYPOINT_COUNT;
            curr_count++;

            if(instructions[i] == waypoints[key])
            {
                distance += curr_count;
                break;
            }
        }
    }
}

int main() {

    std::string instructions = readText("inputs/day_02_input.txt");


    int distance = 0;
    int key = 0; 
    calculate_distance(distance, key, instructions);


    std::cout << "the distance is: " << distance << std::endl;

    std::string rearranged_instructions = "";

    // rearrange constructions to be the furtest
    int curr_key = 0;
    char mostExpensive = 'r';


    while(instructions.size() != 0)
    {
        // for char check expensive, if found push all to new vect
        
        for(size_t j = 0; j<WAYPOINT_COUNT; j++)
        {
            if (instructions.find(waypoints[curr_key]) != std::string::npos) {
                mostExpensive = waypoints[curr_key];// whats found
                break;
            }
            curr_key = (curr_key + WAYPOINT_COUNT - 1) % WAYPOINT_COUNT;
        }

        for(size_t x = 0; x<instructions.size(); x++) 
        {
            if(instructions[x] == mostExpensive) 
            {
                rearranged_instructions.push_back(mostExpensive);
                instructions.erase(x, 1);
                break;
            } 
        }
    }
    
    std::cout << "rearranged str is: " << rearranged_instructions << std::endl;

    int key2 = 0;
    int distance2 = 0;

    calculate_distance(distance2, key2, rearranged_instructions);

    std::cout << "the distance of the rearranged data is: " << distance2 << std::endl;

    // i noticed that i couldve also just counted every occurence and then calc the distance based of this, for better performance (O(n) instead of O(n^2)). But this works :) 
}