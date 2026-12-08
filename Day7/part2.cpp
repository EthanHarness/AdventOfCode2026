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

// ID, type (relative, absolute, between), args
// For type relative would be ID, rel, [x offset, y offset, id]
// For type absolute would be ID, abs, [x, y]
// For type between would be ID, bet, [id 1, id 2]
map<string, tuple<string, vector<string>>> parse_input(const vector<string> &input)
{
    map<string, tuple<string, vector<string>>> res;
    for (const auto &line : input)
    {

        size_t left = 0;
        size_t right;
        vector<string> parsed_by_spaces;
        while ((right = line.find(' ', left)) != string::npos)
        {
            parsed_by_spaces.push_back(line.substr(left, right - left));
            left = right + 1;
        }
        parsed_by_spaces.push_back(line.substr(left));

        tuple<string, vector<string>> parsed_by_args;
        vector<string> args;
        string id = parsed_by_spaces[0];

        // If parsed_by_spaces size is 4 then its absolute
        if (parsed_by_spaces.size() == 4)
        {
            get<0>(parsed_by_args) = "abs";
            string coords = parsed_by_spaces[3];
            int comma = coords.find(',');
            args.push_back(coords.substr(0, comma));
            args.push_back(coords.substr(comma + 1));
        }
        // If parsed_by_spaces size is 5 then its relative
        else if (parsed_by_spaces.size() == 5)
        {
            get<0>(parsed_by_args) = "rel";
            string coords = parsed_by_spaces[2];
            int comma = coords.find(',');
            args.push_back(coords.substr(0, comma));
            args.push_back(coords.substr(comma + 1));
            args.push_back(parsed_by_spaces[4]);
        }
        // If parsed_by_spaces size is 6 then its between
        else
        {
            get<0>(parsed_by_args) = "bet";
            args.push_back(parsed_by_spaces[3]);
            args.push_back(parsed_by_spaces[5]);
        }

        get<1>(parsed_by_args) = args;
        res[id] = parsed_by_args;
    }

    return res;
}

void print_data(const map<string, tuple<string, vector<string>>> &data)
{
    for (const auto &[key, value] : data)
    {
        std::cout << "(" << key << ", " << get<0>(value) << ", [";
        vector<string> items = get<1>(value);
        for (size_t i = 0; i < items.size(); ++i)
        {
            std::cout << items[i] << (i + 1 < items.size() ? ", " : "");
        }

        std::cout << "])\n";
    }
}

void print_tuple(const tuple<string, vector<string>> &tup)
{
    std::cout << "(" << get<0>(tup) << ", [";

    for (size_t i = 0; i < get<1>(tup).size(); ++i)
    {
        std::cout << get<1>(tup)[i] << (i + 1 < get<1>(tup).size() ? ", " : "");
    }

    std::cout << "])\n";
}

pair<int, int> find_id_location(map<string, pair<int, int>> &dependency_map, string &id, map<string, tuple<string, vector<string>>> &input)
{
    cout << id << "\n";
    if (dependency_map.find(id) != dependency_map.end())
        return dependency_map[id];

    tuple<string, vector<string>> &id_tuple = input[id];
    if (get<0>(id_tuple) == "abs")
    {
        pair<int, int> res;
        res.first = stoi(get<1>(id_tuple)[0]);
        res.second = stoi(get<1>(id_tuple)[1]);
        dependency_map[id] = res;
        return res;
    }

    if (get<0>(id_tuple) == "rel")
    {
        pair<int, int> dep_location = find_id_location(dependency_map, get<1>(id_tuple)[2], input);
        int offset_x = stoi(get<1>(id_tuple)[0]);
        int offset_y = stoi(get<1>(id_tuple)[1]);
        pair<int, int> res;
        res.first = dep_location.first + offset_x;
        res.second = dep_location.second + offset_y;
        dependency_map[id] = res;
        return res;
    }

    pair<int, int> dep_1_location = find_id_location(dependency_map, get<1>(id_tuple)[0], input);
    pair<int, int> dep_2_location = find_id_location(dependency_map, get<1>(id_tuple)[1], input);
    pair<int, int> res;
    res.first = (dep_1_location.first + dep_2_location.first) / 2;
    res.second = (dep_1_location.second + dep_2_location.second) / 2;
    return res;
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

    // Parsing needs to support multiple instructions
    // Id's that aren't in instruction but are dependency need to have a way of being found
    // The way is likely through relative or between instructions (probably relative at minimum)
    map<string, tuple<string, vector<string>>> parsed = parse_input(input);
    map<string, pair<int, int>> dependency_map;

    // print_data(parsed);

    string goal = "X";
    pair<int, int> coords = find_id_location(dependency_map, goal, parsed);
    cout << "X coords: " << coords.first << " " << coords.second << "\n";

    return 0;
}