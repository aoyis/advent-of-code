#include <algorithm>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

void solve(const vector<string>& lines) {
    // solution for part 1
    vector<char> colors = {'r', 'o', 'y', 'g', 'b', 'v'};
    int ptr = 0, steps = 0;
    for (char instruction : lines[0]) {
        bool travelled = false;
        while (true) {
            if (!travelled && colors[ptr] == instruction) {
                steps += 6;
                break;
            } else if (travelled && colors[ptr] == instruction) {
                break;
            }
            ptr = (ptr + 1) % colors.size();
            steps++;
            travelled = true;
        }
    }
    cout << steps << endl;
    cout << endl;

    // solution for part 2
    map<char, int> count;
    for (char instruction : lines[0]) {
        count[instruction]++;
    }
    int steps2 = 0;
    steps2 += count['r'] * 6;
    int skip = 0;
    for (int i = colors.size() - 1; i >= 1; i--) {
        int num = count[colors[i]];
        if (num != 0) {
            steps2 += (5 - skip);
            steps2 += (count[colors[i]] - 1) * 6;
            skip = 0;
        } else {
            skip++;
        }
    }
    cout << steps2 << endl;

    return; 
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> lines;
    for (string line; getline(cin, line);) lines.push_back(line);

    solve(lines);
}
