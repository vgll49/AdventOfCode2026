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

// Function to print the adjacency list of the graph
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
}