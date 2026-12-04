#include <iostream>
#include <fstream>
#include <string>

#include <map>
#include <queue>
#include <functional>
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
    priority_queue<Pair, vector<Pair>, less<Pair>> max_heap;
    for (const auto &[key, frequency] : frequency)
    {
        max_heap.push({frequency, key});
        if (max_heap.size() > K)
        {
            max_heap.pop();
        }
    }

    int res = 1;
    while (!max_heap.empty())
    {
        auto [frequency, key] = max_heap.top();
        max_heap.pop();
        cout << frequency << " " << key << "\n";
        res *= key;
    }

    cout << res;

    return 0;
}
