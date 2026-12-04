#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>

using namespace std;

int solve(const vector<string> &data);
bool detect_tree(const vector<string> &data, const int &row_1, const int &col_1, const int &row_2, const int &col_2);
int find_trees_for_hash(const vector<string> &data, const int &row, const int &column);

int main()
{
    // ifstream file("test.txt");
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

    cout << solve(input);

    return 0;
}

int solve(const vector<string> &data)
{
    int res = 0;
    for (int i = 0; i < data.size(); i++)
    {
        for (int j = 0; j < data[i].size(); j++)
        {
            if (data[i][j] == '#')
                res += find_trees_for_hash(data, i, j);
        }
    }
    return res;
}

int find_trees_for_hash(const vector<string> &data, const int &row, const int &column)
{
    int count = 0;
    for (int i = row; i < data.size(); i++)
    {
        for (int j = 0; j < data[i].size(); j++)
        {
            // Ensure this is always in the top left
            if (i == row && j <= column)
            {
                continue;
            }

            if (data[i][j] == '#' && detect_tree(data, row, column, i, j))
            {

                count++;
            }
        }
    }
    return count;
}

bool detect_tree(const vector<string> &data, const int &row_1, const int &col_1, const int &row_2, const int &col_2)
{
    // cout << row_1 << " " << col_1 << " " << row_2 << " " << col_2 << "\n";
    int offset1 = col_2 - col_1; // Could be less than 0 (Not sure if being 0 is allowed)
    int offset2 = row_2 - row_1; // Strictly posative
    int sign = offset1 >= 0 ? -1 : 1;

    int next_col = col_1 + (sign * offset2);
    int next_row = row_1 + abs(offset1);

    // cout << next_row << " " << next_col << "\n";

    if (next_row >= data.size() || next_col < 0 || next_col >= data[next_row].size())
    {
        return false;
    }

    // First 2 checks are to avoid double counting certain squares
    if (next_row < row_2 || (next_row == row_2 && next_col < col_2) || data[next_row][next_col] != '#')
    {
        return false;
    }

    int final_col = next_col + offset1;
    int final_row = next_row + offset2;

    // cout << final_row << " " << final_col << "\n";

    if (final_row >= data.size() || final_col < 0 || final_col >= data[final_row].size())
    {
        return false;
    }

    if (data[final_row][final_col] != '#')
    {
        return false;
    }

    // cout << "FOUND\n";
    return true;
}
