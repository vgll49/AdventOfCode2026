#include <iostream>
#include "utils.h"
#include <unordered_set>
#include <functional>

struct Coord {
    int x;
    int y;

    bool operator==(const Coord& other) const = default;
};


struct CoordHash {
    std::size_t operator()(const Coord& c) const {
        std::size_t h1 = std::hash<int>{}(c.x);
        std::size_t h2 = std::hash<int>{}(c.y);

        return h1 ^ (h2 << 1);
    }
};

int main() {

    std::vector<std::string> input = readTextWithNewline("inputs/day_03_input.txt");

    std::unordered_set<Coord, CoordHash> tree_positions;

    int tree_count = 0;

    for (size_t y = 0; y < input.size(); y++) {
        for (size_t x = 0; x < input[y].size(); x++) {

            char c = input[y][x];

            if(c == '#')
            {
                // reversed because 2D Array to actual coordinates
                tree_positions.insert({x, y});
                tree_count++;
            }
        }
    }

    std::cout << "tree count is: " << tree_count << std::endl;


    int diagonal_hits = 0;

        for (const Coord& a : tree_positions) {
            for (const Coord& b : tree_positions) {

                // PART ONE CODE
                // if (tree_positions.contains({top_left_corner.x, diagonal_candidate.y}) && tree_positions.contains({diagonal_candidate.x, top_left_corner.y})) 
                // {
                //     // check if SQUARES not just rectangles 
                //     int left_right = top_left_corner.x - diagonal_candidate.x;
                //     int left_down = top_left_corner.y - diagonal_candidate.y;

                //     if(left_right == left_down)
                //     {
                //         square_count++;
                //     }
                // }

                // Skip identical points
                if (a == b)
                    continue;

                // Process each unordered pair only once
                if (a.x > b.x || (a.x == b.x && a.y > b.y))
                    continue;

                int dx = b.x - a.x;
                int dy = b.y - a.y;

                // corners must have integer coordinates
                if ((dx - dy) % 2 != 0)
                    continue;

                // calc two corners
                Coord c1 = {
                    (a.x + b.x - dy) / 2,
                    (a.y + b.y + dx) / 2
                };

                Coord c2 = {
                    (a.x + b.x + dy) / 2,
                    (a.y + b.y - dx) / 2
                };

                if (tree_positions.contains(c1) &&
                    tree_positions.contains(c2)) {

                    diagonal_hits++;
                }
            }
        }

        // Every square has two diagonals
        int square_count = diagonal_hits / 2;

        std::cout << "found squares: " << square_count << std::endl;

        return 0;
    }