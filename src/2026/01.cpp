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
    map<string, int> ids;
    for (string line : lines) {
        ids[line]++;
    }
    
    vector<pair<int, string>> val;
    val.reserve(ids.size());
    for (const auto& [entry, count] : ids) {
        // cout << entry << " " << count << '\n';
        val.emplace_back(count, entry);
    }

    sort(val.rbegin(), val.rend());
    long long most = 1, least = 1;
    for (int i = 0; i < 3; i++) {
        most *= stoll(val[i].second);
        least *= stoll(val[ids.size() - i - 1].second);
    }

    cout << most << " " << least << '\n';

    return;
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> lines;
    for (string line; getline(cin, line);) lines.push_back(line);

    solve(lines);
}
