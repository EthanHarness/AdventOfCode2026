#include <iostream>
#include <fstream>
#include <string>

#include <cmath>
#include <cassert>
#include <map>
#include <queue>
#include <algorithm>
#include <tuple>

using namespace std;

int solve(const vector<vector<int>> &input);
vector<vector<int>> create_adjacency(const vector<string> &input);
int find_corner_light(const vector<vector<int>> &adj);
tuple<int, int, int> find_next_light(const vector<vector<int>> &adj, int current_light, int exclusion1, int exclusion2);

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
    cout << grid_size << " ";
    int moves = grid_size / 2;
    int current_light = find_corner_light(adj);

    int moves_made = 0;
    int exclusion1 = 0;
    int exclusion2 = 0;
    while (moves_made < moves)
    {
        tuple<int, int, int> tup = find_next_light(adj, current_light, exclusion1, exclusion2);
        current_light = get<0>(tup);
        exclusion1 = get<1>(tup);
        exclusion2 = get<2>(tup);
        moves_made++;
    }
    return current_light;
}

int find_corner_light(const vector<vector<int>> &adj)
{
    int res = 0;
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
            return i;
        }
    }

    return 0;
}

tuple<int, int, int> find_next_light(const vector<vector<int>> &adj, int current_light, int exclusion1, int exclusion2)
{
    int light_1 = 0, light_2 = 0;
    for (int i = 1; i < adj[current_light].size(); i++)
    {
        if (adj[current_light][i] == 1 && i != exclusion1 && i != exclusion2)
        {
            if (light_1 == 0)
            {
                light_1 = i;
            }
            else
            {
                light_2 = i;
                break;
            }
        }
    }

    for (int i = 1; i < adj[current_light].size(); i++)
    {
        if (i != current_light && adj[light_1][i] == 1 && adj[light_2][i] == 1)
        {
            return tuple<int, int, int>{i, light_1, light_2};
        }
    }

    return tuple<int, int, int>{0, 0, 0};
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
