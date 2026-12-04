#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int convert_char_to_position(const char &character);
int solve(const string &data);

int main()
{
    ifstream file("puzzle_2_input.txt");
    if (!file.is_open())
    {
        cerr << "Error: Could not open the file.\n";
        return 1;
    }

    string data;
    getline(file, data);
    int solution = solve(data);
    cout << solution;
    file.close();

    return 0;
}

int solve(const string &data)
{
    int current_position = 0;
    int distance_traveled = 0;
    int next;

    for (const char &c : data)
    {
        next = convert_char_to_position(c);
        distance_traveled += next - current_position > 0 ? next - current_position
                                                         : next - current_position + 6;

        cout << c << " " << current_position << " " << next << " " << distance_traveled << "\n";
        current_position = next;
    }

    return distance_traveled;
}

int convert_char_to_position(const char &character)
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
