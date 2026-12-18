#include <algorithm>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

void solve(const vector<string>& lines) {
    // solution
    int total = 0, last_total = 0;
    for (string line : lines) {
        string instruction, check1, check2;
        int size_s = static_cast<int>(line.size());
        for (int i = 1; i <= size_s; i++) {
            string ref = line.substr(0, i);
            bool found = true;
            for (int j = 0; j < size_s; j++) {
                char tar = ref[j % i];
                char cur = line[j];
                if (cur != '?') {
                    if (tar == '?') {
                        ref[j % i] = cur;
                        continue;
                    } else if (tar == cur) {
                        continue;
                    } else {
                        found = false;
                        break;
                    }
                }
            }
            if (found) {
                total += i;
                break;
            }
        }
        if (total == last_total) {
            total += size_s;
        }
        last_total = total;
    }

    cout << total << endl;

    return; 
}


void solve2(const vector<string>& lines) {
    vector<string> new_lines(1, "");
    for (string line : lines) {
        new_lines[0] += line;
    }

    solve(new_lines);
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> lines;
    for (string line; getline(cin, line);) lines.push_back(line);

    solve(lines);
    solve2(lines);
}
