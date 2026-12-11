#include <algorithm>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>
using namespace std;


void solve1(const vector<string>& lines) {
    // Empty lines
    if (lines.empty()) {
        cout << 0 << endl;
        return;
    }

    // solution
    int size_r = static_cast<int>(lines.size());
    int size_c = static_cast<int>(lines[0].size());
    vector<vector<int>> tree_map(size_r, vector<int>(size_c, 0));
    vector<pair<int, int>> trees; 

    for (int r = 0; r < size_r; r++) {
        for (int c = 0; c < size_c; c++) {
            if (lines[r][c] == '#') {
                tree_map[r][c] = 1;
                trees.push_back({r, c});
            }
        }
    }

    auto has_tree = [&](pair<int, int> T) -> bool {
        return (
            T.first >= 0 && T.first < size_r
            && T.second >=0 && T.second < size_c
            && tree_map[T.first][T.second] == 1
        );
    };

    long long count = 0;
    int n = static_cast<int>(trees.size());
    for (int i = 0; i < n; i++) {
        pair<int, int> A = trees[i];
        for (int j = i + 1; j < n; j++) {
            pair<int, int> B = trees[j];

            int delta_r = B.first - A.first;
            int delta_c = B.second - A.second;
            pair<int, int> C = {A.first - delta_c, A.second + delta_r};
            pair<int, int> D = {B.first - delta_c, B.second + delta_r};

            if (A < C && A < D && has_tree(C) && has_tree(D)) {
                count++;
            }
        }
    }
    cout << count << endl;

    return; 
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> lines;
    for (string line; getline(cin, line);) lines.push_back(line);

    solve1(lines);
}
