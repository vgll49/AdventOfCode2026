#include <iostream>
#include <algorithm>
#include <sstream>
#include <string>
#include "utils.h"
#include <vector>
#include <set>
#include <unordered_set>
#include <queue>
#include <chrono>


int octa(int num) 
{
    int octal = 0;
    int multiplier = 1;

    while(num > 0)
    {   
        octal += (num % 8) * multiplier;
        multiplier *= 10;
        num /= 8;
    }   

    return octal;
}

int append(int digit, int value)
{
    if(value == 0)
    {
        return digit;
    }

    return value * 10 + digit;
}

int mul(int digit, int value)
{
    return value * digit;
}

int divide(int digit, int value)
{
    return value/digit;
}

int repl(int old_digit, int new_digit, int value)
{
    if(value == 0)
    {
        return new_digit;
    }

    std::string val_str = std::to_string(value);
    std::string old_digit_str = std::to_string(old_digit);
    std::string new_digit_str = std::to_string(new_digit);
    std::replace(val_str.begin(), val_str.end(), old_digit_str[0], new_digit_str[0]);
    
    return std::stoi(val_str);
}

int bksp(int value)
{
    if(value < 10)
    {
        return 0;
    }

    return value / 10;
}

int microwaving(int value, std::string instruction)
{
    int result = 0;
    if (instruction.find("->") != std::string::npos) {
        // [1->9]
        result = repl(
            std::stoi(instruction.substr(1, 1)),
            std::stoi(instruction.substr(4, 1)),
            value
        );
    }
    else {
        switch (instruction[1]) {
            case '*':
                //[*9]
                result = mul(
                    std::stoi(instruction.substr(2, 1)),
                    value
                );
                break;
            case '/':
                result = divide(
                    std::stoi(instruction.substr(2, 1)),
                    value
                );
                break;
            case 'o':
                result = octa(value);
                break;
            case 'b':
                // Backspace
                result = bksp(value);
                break;
            default:
                // Numeric button, e.g. [9]
                result = append(
                    std::stoi(instruction.substr(1, 1)),
                    value
                );
                break;
        }
    }

    return result;
}

int main()
{
    std::cout << "Hello Day 05!" << '\n';

    std::string example_input = readText("inputs/day_05_example_input.txt");
    std::string input = readText("inputs/day_05_input.txt");

    std::stringstream sstream(input);
    std::string instruction;

    std::vector<std::string> instructions;

    // fill vector with single instruction
    while (sstream >> instruction) {        
        instructions.push_back(instruction);
    }

    std::set<int> results = {0};

    // some happy brute-forcing
    for (size_t i = 0; i < instructions.size(); i++) {
        int val1 = microwaving(0, instructions[i]);
        results.insert(val1);

        for (size_t j = 0; j < instructions.size(); j++) {
            int val2 = microwaving(val1, instructions[j]);
            results.insert(val2);

            for (size_t k = 0; k < instructions.size(); k++) {
                int val3 = microwaving(val2, instructions[k]);
                results.insert(val3);
            }
        }
    }

    int sum = 0;

    for(const auto& res : results)
    {
        sum += res;
    }

    std::cout << "sum of numbers is: " << sum << '\n';

    // --- PART TWO --- (rip brute force lol)
    
    std::unordered_set<int> results_part_two = {0};
    std::queue<int> pending_values;
    pending_values.push(0);

    // to measure the elapsed time for this algorithm
    auto start = std::chrono::steady_clock::now();

    //(O(b*v))
    while(!pending_values.empty())
    {
        int current = pending_values.front();
        pending_values.pop();
        
        for (const auto& inst : instructions) {
            int instruction_value = microwaving(current, inst);

            if(results_part_two.contains(instruction_value))
            {
                continue;
            } else if(instruction_value < 10000)
            {
                results_part_two.insert(instruction_value);
                pending_values.push(instruction_value);
            }
        }
    }

    // long long bc im not sure how big this will get
    long long sum_part_two = 0;

    for(const auto& res : results_part_two)
    {
        sum_part_two += res;
    }

    auto end = std::chrono::steady_clock::now();

    std::chrono::duration<double, std::milli> elapsed = end - start;

    std::cout << "Time: " << elapsed.count() << " ms\n";

    std::cout << "sum of numbers is: " << sum_part_two << '\n';

}
