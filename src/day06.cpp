#include <iostream>
#include "utils.h"
#include <vector>
#include <string>
#include <sstream>
#include <cmath>
#include <unordered_set>
#include <array>
#include <queue>

struct Graph 
{
    std::unordered_map<int, std::vector<int>> adj_list;   
};

void add_edge(Graph& graph, int src, int dest)
{
    std::cout << "add edge for src: " << src << " dest: " << dest << '\n';
    graph.adj_list[src].push_back(dest);
}

void populate_graph_from_input(Graph& graph, std::vector<std::string> input)
{
    for(const auto& line : input)
    {
        // extract src
        std::size_t pos = line.find('-');
        int src = std::stoi(line.substr(0, pos));
        std::cout << "src: " << src << '\n';


        std::stringstream strs(line.substr(pos+1));
            
        std::string token;
        
        // extract (potentially) multiple dest values
        while (std::getline(strs, token, ',')) 
        {
            int dest = std::stoi(token);
            
            add_edge(graph, src, dest);
            
            // indirected graph, so also fill with the reversed connection
            add_edge(graph, dest, src);
        }
    }
}

std::vector<int> extract_corner_ids(Graph& graph)
{
    std::vector<int> tmp{};

    for(const auto& entry : graph.adj_list)
    {
        if(entry.second.size() == 2)
        {
            tmp.push_back(entry.first);
        }
    }

    return tmp;
}

// function to print the adjacency list of the graph
void print_graph(const Graph& g)
{
    for (const auto& [vertex, neighbors] : g.adj_list) {
        std::cout << vertex << ": ";

        for (int neighbor : neighbors) {
            std::cout << neighbor << " -> ";
        }

        std::cout << "NULL\n";
    }
}

std::unordered_set<int> bfs(Graph& graph, int corner_id, int edges_to_middle)
{
    std::unordered_set<int> candidates{};
    std::unordered_set<int> discovered{};
    std::queue<int> to_visit;
    
    // init this 
    discovered.insert(corner_id);
    to_visit.push(corner_id);

    int curr_depth = 0;

    while(!to_visit.empty() && curr_depth <= edges_to_middle)
    {
    // How many vertices are waiting at this depth?
        std::size_t level_size = to_visit.size();

        // Process exactly those vertices
        for (std::size_t i = 0; i < level_size; ++i)
        {
            int curr_vertix = to_visit.front();
            to_visit.pop();

            if(curr_depth == edges_to_middle) 
            {   
                std::cout << "candidate found: " << curr_vertix << '\n';
                candidates.insert(curr_vertix);
            }

            for(const auto& vertix : graph.adj_list[curr_vertix])
            {
                if(!discovered.contains(vertix))
                {
                    discovered.insert(vertix);
                    to_visit.push(vertix);
                }
                continue;
            }        
        }

        curr_depth++;
    }

    return candidates;
}

std::unordered_map<int, int> bfs_distances(
    const std::unordered_map<int, std::vector<int>>& adj_list,
    int start)
{
    std::queue<int> q;
    std::unordered_map<int, int> distances;

    q.push(start);
    distances[start] = 0;

    while (!q.empty())
    {
        int current = q.front();
        q.pop();

        for (int neighbor : adj_list.at(current))
        {
            if (!distances.contains(neighbor))
            {
                distances[neighbor] = distances[current] + 1;
                q.push(neighbor);
            }
        }
    }

    return distances;
}

std::pair<int, int> transform(int x, int y, int n, int orientation)
{
    switch (orientation)
    {
        case 0: return {x, y};
        case 1: return {n - y, x};
        case 2: return {n - x, n - y};
        case 3: return {y, n - x};
        case 4: return {n - x, y};
        case 5: return {x, n - y};
        case 6: return {y, x};
        case 7: return {n - y, n - x};
    }

    return {x, y};
}

int main()
{
    std::cout << "Hello Day 6!" << '\n';
    std::vector<std::string> example_input = readTextWithNewline("inputs/day_06_example_input.txt");
    std::vector<std::string> real_input = readTextWithNewline("inputs/day_06_input.txt");

    std::vector<std::string> input = real_input;

    std::unordered_map<int, int> test;

    for(const auto& instruction : example_input)
    {
        std::cout << instruction << '\n';
    
    }

    Graph giraffe{};

    populate_graph_from_input(giraffe, input);

    print_graph(giraffe);

    std::vector<int> corner_ids = extract_corner_ids(giraffe);

    int num_vertices = giraffe.adj_list.size();
    int edges_to_middle  = sqrt(num_vertices) -1;

    std::cout << num_vertices << '\n';
    std::cout << "edges to the middle: " << edges_to_middle << '\n';
    std::cout << "Hello dear elves, the middle of your grid is : " << '\n'; 
    
    std::array<std::unordered_set<int>, 4> corner_sets;


    for(size_t i = 0; i < corner_ids.size(); i++)
    {
        std::cout << "corner: " << corner_ids[i]<< '\n';

        corner_sets[i] = bfs(giraffe, corner_ids[i], edges_to_middle);
        // use bfs to find ids with 2 operations form corner 
        
        std::cout << "size of set: " << i << " is : " << corner_sets.size() << '\n';
    }

    int intersection = 0;

    for (int x : corner_sets[0])
    {
        if (corner_sets[1].contains(x) &&
            corner_sets[2].contains(x) &&
            corner_sets[3].contains(x))
        {
            intersection = x;
        }
    }

    std::cout << "The middle of the grid is: " << intersection << '\n';

    // --- PART TWO --- 
    // Cords are (y,x)
    // The light with ID 1 goes at coordinates 47,30.
    // The light with ID 2 goes at coordinates 29,59.
    // The light with ID 3 goes at coordinates 56,35.

    struct GridPosition
    {
        int row;
        int column;
    };

    struct Grid
    {
        std::unordered_map<int, GridPosition> positions;
    };

    Grid grid;

    // start with some corner to align grid, orienteation later
    int corner_a = corner_ids[0];
    std::cout << "corner id: " << corner_a << '\n';

    std::unordered_map<int, int> distances_a =  bfs_distances(giraffe.adj_list, corner_a);

    int corner_c = -1;
    int max_distance = -1;

    for (int corner : corner_ids)
    {
        if (corner == corner_a)
            continue;

        if (distances_a.at(corner) > max_distance)
        {
            max_distance = distances_a.at(corner);
            corner_c = corner;
        }
    }

    std::cout << "corner_c: " << corner_c << '\n';

    int corner_b = -1;
    int corner_d = -1;

    for (int corner : corner_ids)
    {
        if (corner == corner_a || corner == corner_c)
            continue;

        if (corner_b == -1)
            corner_b = corner;
        else
            corner_d = corner;
    }

    std::cout << "A: " << corner_a << '\n';
    std::cout << "B: " << corner_b << '\n';
    std::cout << "C: " << corner_c << '\n';
    std::cout << "D: " << corner_d << '\n';
    
    int side_length = static_cast<int>(std::sqrt(num_vertices));

    if (side_length * side_length != num_vertices)
    {
        throw std::runtime_error("grid not a square");
    }

    int width = side_length - 1;  
    int height = side_length - 1;

    auto distances_b = bfs_distances(giraffe.adj_list, corner_b);
    auto distances_d = bfs_distances(giraffe.adj_list, corner_d);

    for (const auto& [id, neighbours] : giraffe.adj_list)
    {
        int d_a = distances_a.at(id);
        int d_b = distances_b.at(id);
        int d_d = distances_d.at(id);

        int x = (d_a - d_b + width) / 2;
        int y = (d_a - d_d + height) / 2;

        grid.positions[id] = {y, x};


    }
            

    int target1x = 47, target1y = 30;
    int target2x = 29, target2y = 59;
    int target3x = 56, target3y = 35;

    int correct_orientation = -1;
    int correct_offset_x = 0;
    int correct_offset_y = 0;

    for (int orientation = 0; orientation < 8; orientation++)
    {
        auto [x1, y1] = transform(
            grid.positions.at(1).column,
            grid.positions.at(1).row,
            width, orientation
        );

        auto [x2, y2] = transform(
            grid.positions.at(2).column,
            grid.positions.at(2).row,
            width, orientation
        );

        auto [x3, y3] = transform(
            grid.positions.at(3).column,
            grid.positions.at(3).row,
            width, orientation
        );

        int current_offset_x = target1x - x1;
        int current_offset_y = target1y - y1;

        if (x2 + current_offset_x == target2x &&
            y2 + current_offset_y == target2y &&
            x3 + current_offset_x == target3x &&
            y3 + current_offset_y == target3y)
        {
            correct_orientation = orientation;
            correct_offset_x = current_offset_x;
            correct_offset_y = current_offset_y;

            std::cout << "Correct orientation: "
                    << orientation << '\n';

            break;
        }
    }

    for (auto& [id, pos] : grid.positions)
    {
        auto [x, y] = transform(
            pos.column,
            pos.row,
            width,
            correct_orientation
        );

        pos.column = x + correct_offset_x;
        pos.row = y + correct_offset_y;
    }

    const GridPosition result = grid.positions.at(2026);

    std::cout << "2026 coords are: ("
          << result.column << ", "
          << result.row << ")\n";
}