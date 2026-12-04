#include <iostream>
#include <fstream>
#include <string>

#include <map>
#include <queue>
#include <algorithm>

using namespace std;

int main()
{
    ifstream file("puzzle_1_input.txt");
    if (!file.is_open())
    {
        cerr << "Error: Could not open the file.\n";
        return 1;
    }

    string line;
    map<int, int> frequency;
    while (getline(file, line))
    {
        int val = stoi(line);
        frequency[val]++;
    }

    file.close();

    const int K = 3;
    using Pair = pair<int, int>;
    priority_queue<Pair, vector<Pair>, greater<Pair>> min_heap;
    for (const auto &[key, frequency] : frequency)
    {
        min_heap.push({frequency, key});
        if (min_heap.size() > K)
        {
            min_heap.pop();
        }
    }

    int res = 1;
    while (!min_heap.empty())
    {
        auto [frequency, key] = min_heap.top();
        min_heap.pop();
        cout << frequency << " " << key << "\n";
        res *= key;
    }

    cout << res;

    return 0;
}
