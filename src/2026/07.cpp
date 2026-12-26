#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#include "utils/string.hpp"

using namespace std;
using namespace utils;


string from_ref(const string& offset, const string& ref) {
    vector<string> ref_coord = split(ref, ',');
    vector<string> offset_coord = split(offset, ',');
    for (int i = 0; i < 2; i++) {
        if (offset_coord[i][0] == '+') {
            ref_coord[i] = to_string(stoi(ref_coord[i]) + stoi(offset_coord[i].substr(1)));
        } else if (offset_coord[i][0] == '-') {
            ref_coord[i] = to_string(stoi(ref_coord[i]) - stoi(offset_coord[i].substr(1)));
        }
    }
    string new_ref = ref_coord[0] + ',' + ref_coord[1];

    return new_ref;
}


string between_refs(const string& ref1, const string& ref2) {
    vector<string> ref1_coord = split(ref1, ',');
    vector<string> ref2_coord = split(ref2, ',');
    vector<string> new_ref_coord;
    for (int i = 0; i < 2; i++) {
        new_ref_coord.push_back(
            to_string((stoi(ref1_coord[i]) + stoi(ref2_coord[i])) / 2)
        );
    }
    string new_ref = new_ref_coord[0] + ',' + new_ref_coord[1];

    return new_ref;
}


string get_loc(unordered_map<string, vector<string>>& locations, const string& target) {
    vector<string> instr = locations[target];
    if (instr.size() > 1) {
        if (instr[0] == "at") {
            string temp = instr.back();
            locations[target] = {temp};
        } else if (instr[1] == "from") {
            string ref = get_loc(locations, instr.back());
            locations[target] = {from_ref(instr[0], ref)};
        } else if (instr[0] == "between") {
            string ref1 = get_loc(locations, instr[1]);
            string ref2 = get_loc(locations, instr.back());
            locations[target] = {between_refs(ref1, ref2)};
        }
    }

    return locations[target][0];
}


void solve(const vector<string>& lines) {
    // solution
    unordered_map<string, vector<string>> locations;
    for (string instr : lines) {
        vector<string> split_instr = split(instr);
        vector<string> instr_content(split_instr.begin() + 2, split_instr.end());
        locations[split_instr[0]] = instr_content;
    }

    string coord = get_loc(locations, "SHOVEL");
    print(coord);

    return; 
}


// Solution for part two from claude
/*
Explanation:
Circle back to here!
*/
struct Eq {
    map<int, double> c;       // variable -> coefficient
    double x = 0, y = 0;      // right-hand sides
};

// a -= f * b
void subtract(Eq& a, const Eq& b, double f) {
    for (auto [v, k] : b.c) {
        a.c[v] -= f * k;
        if (fabs(a.c[v]) < 1e-9) a.c.erase(v);
    }
    a.x -= f * b.x;
    a.y -= f * b.y;
}

void solve2(const vector<string>& lines) {
    unordered_map<string, int> ids;
    auto id = [&](const string& s) {
        return ids.try_emplace(s, ids.size()).first->second;
    };

    map<int, Eq> pivots;
    for (const string& line : lines) {
        vector<string> p = split(line);
        Eq e;
        e.c[id(p[0])] += 1;
        if (p[2] == "at") {
            auto at = split(p[3], ',');
            e.x = stod(at[0]);
            e.y = stod(at[1]);
        } else if (p[2] == "between") {
            e.c[id(p[3])] -= 0.5;
            e.c[id(p[5])] -= 0.5;
        } else {                       // "+a,+b from NAME"
            auto off = split(p[2], ',');
            e.c[id(p[4])] -= 1;
            e.x = stod(off[0]);
            e.y = stod(off[1]);
        }

        // remove variables that already have a pivot
        Eq original = e;
        for (auto [v, k] : original.c)
            if (pivots.count(v)) subtract(e, pivots[v], k);

        if (e.c.empty()) continue;     // adds nothing new

        // normalize on the largest coefficient
        pair<int, double>  best = *e.c.begin();
        for (auto term : e.c)
            if (fabs(term.second) > fabs(best.second)) best = term;
        for (auto& [v, k] : e.c) k /= best.second;
        e.x /= best.second;
        e.y /= best.second;

        // eliminate the new pivot from the older rows
        for (auto& [v, row] : pivots)
            if (row.c.count(best.first)) subtract(row, e, row.c[best.first]);
        pivots[best.first] = e;
    }

    int x = id("X");
    if (pivots.count(x) && pivots[x].c.size() == 1)
        cout << llround(pivots[x].x) << ',' << llround(pivots[x].y) << '\n';
    else
        cout << "X is not determined by these equations\n";
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> lines;
    for (string line; getline(cin, line);) lines.push_back(line);

    solve(lines);
    solve2(lines);
}
