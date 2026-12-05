#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cassert>
#include <map>
#include <queue>
#include <algorithm>

using namespace std;

int solve(const vector<string> &data);
vector<string> parse(const string &data);
string perform_operation(const string &current, const string &operation);
void process_next(queue<string> &remaining_vals, map<int, bool> &reachable, const vector<string> &data);

string append(const string &current, const string &number);
string multiply(const string &current, const string &number);
string divide(const string &current, const string &number);
string replace(const string &current, const string &num1, const string &num2);
string convert_octal(const string &current);
string remove_right(const string &current);

int main()
{
    ifstream file("input.txt");
    if (!file.is_open())
    {
        cerr << "Error: Could not open the file.\n";
        return 1;
    }

    string line;
    getline(file, line);
    file.close();

    vector<string> parsed_input = parse(line);
    cout << solve(parsed_input);

    return 0;
}

int solve(const vector<string> &data)
{
    queue<string> vals_to_process;
    map<int, bool> reachable;
    vals_to_process.push("0");
    reachable[0] = true;
    int res = 0;

    while (!vals_to_process.empty())
    {
        process_next(vals_to_process, reachable, data);
    }

    for (const auto &kv : reachable)
    {
        res += kv.first;
    }

    return res;
}

vector<string> parse(const string &data)
{
    int start = 0;
    int n = data.size();
    int next = 0;
    vector<string> result;

    while ((next = data.find(' ', start)) != string::npos)
    {
        result.push_back(data.substr(start, next - start));
        start = next + 1;
        if (start >= n)
            break;
    }

    result.push_back(data.substr(start));
    return result;
}

string append(const string &current, const string &number)
{
    if (current.size() == 1 && current[0] == '0')
    {
        return number;
    }

    return current + number;
}

string multiply(const string &current, const string &number)
{
    return to_string(stoi(current) * stoi(number));
}

// Assuming number never 0
string divide(const string &current, const string &number)
{
    return to_string(stoi(current) / stoi(number));
}

// I think num1 and num2 are only ever 1 digit long, but I think generalizing it isn't that difficult
// They should always have same size though
string replace(const string &current, const string &num1, const string &num2)
{
    int size = num1.size();
    assert(size == num2.size());
    string res = "";

    for (int i = 0; i < current.size(); i++)
    {
        if ((i + size) > current.size())
        {
            res += current[i];
            break;
        }

        string sub = current.substr(i, size);
        if (sub == num1)
        {
            res += num2;
            i += (size - 1);
        }
        else
        {
            res += current[i];
        }
    }

    return res;
}

string convert_octal(const string &current)
{
    int converted = stoi(current);
    if (converted == 0)
        return "0";
    int front;
    string res = "";

    while (converted >= 8)
    {
        front = converted % 8;
        converted /= 8;
        res.insert(0, to_string(front));
    }

    if (converted == 0)
        return res;
    res.insert(0, to_string(converted));
    return res;
}

string remove_right(const string &current)
{
    int size = current.size();
    if (size == 1)
        return "0";
    return current.substr(0, size - 1);
}

string perform_operation(const string &current, const string &operation)
{
    int size = operation.size();
    assert(size > 2);
    string parsed_operation = operation.substr(1, size - 2); // removes parentheses
    size -= 2;
    const char &first = parsed_operation[0];
    bool has_special_pos2 = first == '*' || first == '/' || first == 'o' || first == 'b';

    if (!has_special_pos2)
    {
        int dash_loc = parsed_operation.find('-', 0);
        bool is_replace = dash_loc != string::npos;
        if (is_replace)
        {
            string str1 = parsed_operation.substr(0, dash_loc);
            string str2 = parsed_operation.substr(dash_loc + 2, dash_loc);
            return replace(current, str1, str2);
        }

        return append(current, parsed_operation);
    }

    string argument = parsed_operation.substr(1);
    switch (first)
    {
    case '*':
        return multiply(current, argument);
    case '/':
        return divide(current, argument);
    case 'o':
        return convert_octal(current);
    case 'b':
        return remove_right(current);
    default:
        return multiply(current, argument); // Should never hit
    }
}

void process_next(queue<string> &remaining_vals, map<int, bool> &reachable, const vector<string> &data)
{
    const int max_val = 9999;
    string next = remaining_vals.front();
    remaining_vals.pop();

    for (const auto &op : data)
    {
        string result = perform_operation(next, op);
        int converted = stoi(result);
        if (converted > max_val || reachable.find(converted) != reachable.end())
            continue;

        remaining_vals.push(result);
        reachable[converted] = true;
    }
}