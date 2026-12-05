#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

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
    string input;
    while (getline(file, line))
    {
        input += line;
    }
    file.close();

    cout << find_fewest_instructions(input);

    return 0;
}

int find_fewest_instructions(const string &barcode)
{
    const int n = barcode.size();
    vector<pair<int, char>> known;

    for (int i = 0; i < n; i++)
    {
        if (barcode[i] != '?')
        {
            known.emplace_back(i, barcode[i]);
        }
    }

    vector<char> letter_position(n, '\0');

    for (int pattern_size = 1; pattern_size < n; pattern_size++)
    {
        fill(letter_position.begin(), letter_position.begin() + pattern_size, '\0');
        bool valid = true;

        for (const auto &[i, character] : known)
        {
            char &slot = letter_position[i % pattern_size];
            if (slot == '\0')
            {
                slot = character;
            }
            else if (slot != character)
            {
                valid = false;
                break;
            }
        }

        if (valid)
        {
            return pattern_size;
        }
    }

    return n;
}