#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

int solve(const vector<string> &data);
bool detect_tree(const int &row_offset, const int &column_offset, const int &top_left_column, const vector<string> &data);
int find_trees_for_hash(const vector<string> &data, const int &row, const int &column);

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
    for (int i = column + 1; i < data[row].size(); i++)
    {
        if (data[row][i] == '#' && detect_tree(row, i, column, data))
            count++;
    }
    return count;
}

// row_offset is the row offset of the first 2 trees in potential square
// column_offset is the column offset of the top right tree
// top_left_column is the column offset of the top left tree
// data is the input data
bool detect_tree(const int &row_offset, const int &column_offset, const int &top_left_column, const vector<string> &data)
{
    int diff = column_offset - top_left_column;
    int new_row = row_offset + diff;

    if (new_row >= data.size())
        return false;
    if (data[new_row][top_left_column] != '#')
        return false;
    if (data[new_row][column_offset] != '#')
        return false;

    return true;
}
