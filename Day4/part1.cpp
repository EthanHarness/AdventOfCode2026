#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

int solve(const vector<string> &data);
int find_fewest_instructions(const string &barcode);
int convert_char_to_value(const char &character);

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
    int count = 0;
    for (const string &barcode : data)
    {
        count += find_fewest_instructions(barcode);
    }
    return count;
}

int find_fewest_instructions(const string &barcode)
{
    for (int pattern_size = 1; pattern_size < barcode.size(); pattern_size++)
    {
        bool flag = true;
        vector<int> letter_position(pattern_size, -1);
        for (int i = 0; i < barcode.size(); i++)
        {
            if (barcode[i] == '?')
                continue;

            int letter_conversion = convert_char_to_value(barcode[i]);
            int pattern_position = i % pattern_size;
            if (letter_position[pattern_position] == -1)
            {
                letter_position[pattern_position] = letter_conversion;
                continue;
            }

            if (letter_position[pattern_position] != letter_conversion)
            {
                flag = false;
                break;
            }
        }

        if (flag)
        {
            return pattern_size;
        }
    }

    return barcode.size();
}

int convert_char_to_value(const char &character)
{
    switch (character)
    {
    case 'r':
        return 0;
    case 'o':
        return 1;
    case 'y':
        return 2;
    case 'g':
        return 3;
    case 'b':
        return 4;
    case 'v':
        return 5;
    default:
        return 0;
    }
}
