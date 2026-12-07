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
vector<tuple<string, string, vector<string>>> parse_input(const vector<string> &input)
{
    vector<tuple<string, string, vector<string>>> res;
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

        tuple<string, string, vector<string>> parsed_by_args;
        vector<string> args;
        get<0>(parsed_by_args) = parsed_by_spaces[0];

        // If parsed_by_spaces size is 4 then its absolute
        if (parsed_by_spaces.size() == 4)
        {
            get<1>(parsed_by_args) = "abs";
            string coords = parsed_by_spaces[3];
            int comma = coords.find(',');
            args.push_back(coords.substr(0, comma));
            args.push_back(coords.substr(comma + 1));
        }
        // If parsed_by_spaces size is 5 then its relative
        else if (parsed_by_spaces.size() == 5)
        {
            get<1>(parsed_by_args) = "rel";
            string coords = parsed_by_spaces[2];
            int comma = coords.find(',');
            args.push_back(coords.substr(0, comma));
            args.push_back(coords.substr(comma + 1));
            args.push_back(parsed_by_spaces[4]);
        }
        // If parsed_by_spaces size is 6 then its between
        else
        {
            get<1>(parsed_by_args) = "bet";
            args.push_back(parsed_by_spaces[3]);
            args.push_back(parsed_by_spaces[5]);
        }

        get<2>(parsed_by_args) = args;
        res.push_back(parsed_by_args);
    }

    return res;
}

void print_data(const vector<tuple<string, string, vector<string>>> &data)
{
    for (const auto &[first, second, items] : data)
    {
        std::cout << "(" << first << ", " << second << ", [";

        for (size_t i = 0; i < items.size(); ++i)
        {
            std::cout << items[i] << (i + 1 < items.size() ? ", " : "");
        }

        std::cout << "])\n";
    }
}

void print_tuple(const tuple<string, string, vector<string>> &tup)
{
    std::cout << "(" << get<0>(tup) << ", " << get<1>(tup) << ", [";

    for (size_t i = 0; i < get<2>(tup).size(); ++i)
    {
        std::cout << get<2>(tup)[i] << (i + 1 < get<2>(tup).size() ? ", " : "");
    }

    std::cout << "])\n";
}

bool are_dependencies_found(map<string, pair<int, int>> dependency_map, string arg1, string arg2 = "")
{
    if (dependency_map.find(arg1) == dependency_map.end())
    {
        return false;
    }

    if (arg2 != "" && dependency_map.find(arg2) == dependency_map.end())
    {
        return false;
    }

    return true;
}

const tuple<string, string, vector<string>> &find_id(const vector<tuple<string, string, vector<string>>> &input, const string &id)
{
    for (const auto &el : input)
    {
        if (get<0>(el) == id)
            return el; // Should always be found
    }
}

pair<int, int> solve(map<string, pair<int, int>> &dependency_map, const vector<tuple<string, string, vector<string>>> &input)
{
    const auto &shovel = find_id(input, "SHOVEL");
    print_tuple(shovel);
    return {0, 0};
}

int main()
{
    ifstream file("test.txt");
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

    // Solve needs to find the shovel ID and recursively solve for the coordinates of its dependencies
    vector<tuple<string, string, vector<string>>> parsed = parse_input(input);
    map<string, pair<int, int>> dependency_map;
    solve(dependency_map, parsed);

    return 0;
}