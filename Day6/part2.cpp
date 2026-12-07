#include <iostream>
#include <fstream>
#include <string>

#include <queue>
#include <cmath>
#include <cassert>
#include <map>
#include <queue>
#include <algorithm>
#include <tuple>
#include <unordered_set>

using namespace std;

int solve(map<int, vector<int>>& edge_map, map<int, int>& degree_map);
void populate_maps(const vector<string> &input, map<int, vector<int>>& edge_map, map<int, int>& degree_map);
vector<vector<int>> create_grid(int corner, int grid_size, const map<int, vector<int>>& edge_map, const map<int, int>& degree_map);
int find_corner_light(const map<int, int>& degree_map);

std::vector<std::vector<int>> transpose(const std::vector<std::vector<int>>& matrix) {
    if (matrix.empty() || matrix[0].empty()) {
        return {};
    }

    size_t rows = matrix.size();
    size_t cols = matrix[0].size();

    // Initialize transposed matrix with swapped dimensions
    std::vector<std::vector<int>> result(cols, std::vector<int>(rows));

    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            result[j][i] = matrix[i][j];
        }
    }

    return result;
}

int main()
{
    ifstream file("input.txt");
    if (!file.is_open())
    {
        cerr << "Error: Could not open the file.\n";
        return 1;
    }

    string line;
    vector<string> input;
    while (getline(file, line))
    {
        input.push_back(line);
    }
    file.close();

    map<int, vector<int>> edge_map;
    map<int, int> degree_map;
    populate_maps(input, edge_map, degree_map);

    int res = solve(edge_map, degree_map);

    return 0;
}

void populate_maps(const vector<string> &input, map<int, vector<int>>& edge_map, map<int, int>& degree_map)
{
    vector<pair<int, vector<int>>> parsed_input;
    for (const string &line : input)
    {
        pair<int, vector<int>> parsed_line;
        int dash_loc = line.find('-');

        assert(dash_loc != string::npos);
        parsed_line.first = stoi(line.substr(0, dash_loc));

        int comma_loc = line.find(',');
        int left = dash_loc + 1;
        while (comma_loc != string::npos)
        {
            int val = stoi(line.substr(left, comma_loc - left));
            parsed_line.second.push_back(val);
            left = comma_loc + 1;
            comma_loc = line.find(',', left);
        }
        int val = stoi(line.substr(left));
        parsed_line.second.push_back(val);

        parsed_input.push_back(parsed_line);
    }

    for (const auto &kv_pair : parsed_input)
    {
        int key = kv_pair.first;
        if (edge_map.find(key) == edge_map.end()) {
            edge_map.insert({key, vector<int>()});
            degree_map.insert({key, 0});
        }
        for (const auto &el : kv_pair.second)
        {
            if (edge_map.find(el) == edge_map.end()) {
                edge_map.insert({el, vector<int>()});
                degree_map.insert({el, 0});
            }

            edge_map[key].push_back(el);
            degree_map[key]++;
            edge_map[el].push_back(key);
            degree_map[el]++;
        }
    }
}

int solve(map<int, vector<int>>& edge_map, map<int, int>& degree_map)
{
    int grid_size = sqrt(edge_map.size());
    int corner = find_corner_light(degree_map);

    vector<vector<int>> grid = create_grid(corner, grid_size, edge_map, degree_map);
    grid = transpose(grid);

    pair<int, int> node_1_location;
    pair<int, int> node_2_location;
    pair<int, int> node_3_location; 
    pair<int, int> node_2026_location;

    for (int i = 0; i < grid.size(); i++) {
        for (int j = 0; j < grid[i].size(); j++) {
            if (grid[i][j] == 1) {
                node_1_location.first = i;
                node_1_location.second = j;
                continue;
            }
            if (grid[i][j] == 2) {
                node_2_location.first = i;
                node_2_location.second = j;
                continue;
            }
            if (grid[i][j] == 3) {
                node_3_location.first = i;
                node_3_location.second = j;
                continue;
            }
            if (grid[i][j] == 2026) {
                node_2026_location.first = i;
                node_2026_location.second = j;
            }
        }
    }

    bool check_x_orientation = node_1_location.first > node_2_location.first && node_3_location.first > node_1_location.first;
    bool check_y_orientation = node_1_location.second < node_2_location.second && node_3_location.second < node_2_location.second;

    cout << "\n\n";
    cout << "Condition 1: " << check_x_orientation << "\nCondition 2: " << check_y_orientation << "\n";
    cout << node_1_location.first << " " << node_1_location.second << "\n";
    cout << node_2_location.first << " " << node_2_location.second << "\n";
    cout << node_3_location.first << " " << node_3_location.second << "\n";
    cout << node_2026_location.first << " " << node_2026_location.second << "\n";

    int node_1_shift_x = 47 - node_1_location.first;
    int node_1_shift_y = 30 - node_1_location.second;

    cout << node_2026_location.first + node_1_shift_x << " " << node_2026_location.second + node_1_shift_y; 

    return 0;
}

bool is_node_in_edge_list(int node, const vector<int>& edge_list) {
    for (int x : edge_list) {
        if (x == node) return true;
    }
    return false;
}

int find_node_with_lowest_degree(int node, const map<int, vector<int>>& edge_map,
                                 const map<int, int>& degree_map,
                                 const unordered_set<int>& visited) {
    int lowest_id = -1;
    int lowest_degree = 999;
    for (int potential_node : edge_map.at(node)) {
        if (visited.count(potential_node)) continue; // Prevent backtracking
        if (degree_map.at(potential_node) < lowest_degree) {
            lowest_id = potential_node;
            lowest_degree = degree_map.at(potential_node);
        }
    }
    return lowest_id;
}

int find_next_node(int node, const map<int, vector<int>>& edge_map,
                   const map<int, int>& degree_map,
                   const vector<vector<int>>& grid, int current_row,
                   int current_column, const unordered_set<int>& visited) {
    if (current_row == 0) {
        return find_node_with_lowest_degree(node, edge_map, degree_map, visited);
    }

    int node_above_next = grid[current_row - 1][current_column + 1];
    for (int possible_next_node : edge_map.at(node)) {
        if (!visited.count(possible_next_node) &&
            is_node_in_edge_list(node_above_next, edge_map.at(possible_next_node))) {
            return possible_next_node;
        }
    }
    return -1;
}

int find_next_row(int current_row, const map<int, vector<int>>& edge_map,
                  const map<int, int>& degree_map,
                  const vector<vector<int>>& grid,
                  const unordered_set<int>& visited) {
    int row_start_node = grid[current_row][0];
    for (int potential_node : edge_map.at(row_start_node)) {
        // Any unvisited neighbor of the left-edge node with degree 2 or 3 is the next left-edge node
        if (!visited.count(potential_node) && degree_map.at(potential_node) < 4) {
            return potential_node;
        }
    }
    return -1;
}

vector<vector<int>> create_grid(int corner, int grid_size,
                                const map<int, vector<int>>& edge_map,
                                const map<int, int>& degree_map) {
    vector<vector<int>> grid(grid_size, vector<int>(grid_size, 0));
    unordered_set<int> visited;
    int current = corner;

    for (int i = 0; i < grid_size; i++) {
        for (int j = 0; j < grid_size; j++) {
            grid[i][j] = current;
            cout << current << " ";
            visited.insert(current);

            if (j == grid_size - 1) continue;
            current = find_next_node(current, edge_map, degree_map, grid, i, j, visited);
        }

        cout << "\n";

        if (i == grid_size - 1) continue;
        current = find_next_row(i, edge_map, degree_map, grid, visited);
    }

    return grid;
}

int find_corner_light(const map<int, int>& degree_map)
{
    vector<int> corners;
    for (const auto& kv : degree_map)
    {
        if (kv.second == 2) {
            corners.push_back(kv.first);
        }
    }

    return corners[2];
}
