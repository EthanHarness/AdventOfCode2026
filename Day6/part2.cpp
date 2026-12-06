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

using namespace std;

int solve(const vector<vector<int>> &input);
vector<vector<int>> create_adjacency(const vector<string> &input);
vector<int> find_corner_lights(const vector<vector<int>> &adj);

int non_represented_ids(const vector<vector<int>> &adj);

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

    vector<vector<int>> adj = create_adjacency(input);
    int res = solve(adj);
    cout << res;

    return 0;
}

vector<vector<int>> create_adjacency(const vector<string> &input)
{
    int max_val = 1;
    vector<pair<int, vector<int>>> parsed_input;
    for (const string &line : input)
    {
        pair<int, vector<int>> parsed_line;
        int dash_loc = line.find('-');

        assert(dash_loc != string::npos);
        parsed_line.first = stoi(line.substr(0, dash_loc));
        if (parsed_line.first > max_val)
            max_val = parsed_line.first;

        int comma_loc = line.find(',');
        int left = dash_loc + 1;
        while (comma_loc != string::npos)
        {
            int val = stoi(line.substr(left, comma_loc - left));
            parsed_line.second.push_back(val);
            if (val > max_val)
                max_val = val;
            left = comma_loc + 1;
            comma_loc = line.find(',', left);
        }
        int val = stoi(line.substr(left));
        parsed_line.second.push_back(val);

        parsed_input.push_back(parsed_line);
    }

    vector<vector<int>> res(max_val + 1, vector<int>(max_val + 1));
    for (const auto &kv_pair : parsed_input)
    {
        int key = kv_pair.first;
        for (const auto &el : kv_pair.second)
        {
            res[key][el] = 1;
            res[el][key] = 1;
        }
    }
    return res;
}

int solve(const vector<vector<int>> &adj)
{
    int blank_ids = non_represented_ids(adj);
    int grid_size = sqrt(adj.size() - 1 - blank_ids);
    vector<int> corners = find_corner_lights(adj);

    return 0;
}

vector<int> bfs_from_corner(const vector<vector<int>> &adj, int corner, int goal){
    queue<tuple<int, int, int>>}

vector<int> find_corner_lights(const vector<vector<int>> &adj)
{
    vector<int> res;
    for (int i = 1; i < adj.size(); i++)
    {
        int num_connections = 0;
        for (int j = 1; j < adj.size(); j++)
        {
            if (adj[i][j] == 1)
            {
                num_connections += 1;
            }
        }

        if (num_connections == 2)
        {
            res.push_back(i);
        }
    }

    return res;
}

int non_represented_ids(const vector<vector<int>> &adj)
{
    int count = 0;
    for (int i = 1; i < adj.size(); i++)
    {
        int connection_count = 0;
        for (int j = 1; j < adj[i].size(); j++)
        {
            if (adj[i][j] == 1)
            {
                connection_count++;
                break;
            }
        }

        if (connection_count == 0)
        {
            count++;
        }
    }

    return count;
}
