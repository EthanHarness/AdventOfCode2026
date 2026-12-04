#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int convert_char_to_position(const char &character);
int solve(const string &data);
int get_best_position(int current_position, int (&freq_array)[6]);
int decrement_by_one(int current_position);

int main()
{
    ifstream file("puzzle_2_input.txt");
    // ifstream file("test_input.txt");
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
    int length = data.size();
    int count = 0;
    int next;
    int distance_traveled = 0;
    int freq_array[6] = {0, 0, 0, 0, 0, 0};

    for (const char &c : data)
    {
        freq_array[convert_char_to_position(c)]++;
    }

    while (count < length)
    {
        next = get_best_position(current_position, freq_array);
        freq_array[next]--;
        count++;
        distance_traveled += next - current_position > 0 ? next - current_position
                                                         : next - current_position + 6;
        current_position = next;
    }

    return distance_traveled;
}

int get_best_position(int current_position, int (&freq_array)[6])
{
    if (freq_array[current_position] != 0)
        return current_position;

    while (true)
    {
        current_position = decrement_by_one(current_position);
        if (freq_array[current_position] != 0)
            return current_position;
    }
}

int decrement_by_one(int current_position)
{
    return current_position - 1 == -1 ? 5 : current_position - 1;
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
