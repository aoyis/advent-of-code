#include <algorithm>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <cstdlib>     // abs for int
#include <climits>     // for INT_MIN/MAX
#include <tuple>       // tuple, structured bindings on tuples
#include <vector>

#include "utils/algorithm.hpp"
#include "utils/data.hpp"
#include "utils/string.hpp"

using namespace std;
using namespace utils;


pair<int, int> locate(vector<tuple<int, int, int>> ref_nodes) {
    int u_lo = INT_MIN, u_hi = INT_MAX, v_lo = INT_MIN, v_hi = INT_MAX;
    for (auto& [u, v, d] : ref_nodes) {
        int x = u, y = v;
        u = x + y;
        v = x - y;
        u_lo = max(u_lo, u - d);
        u_hi = min(u_hi, u + d);
        v_lo = max(v_lo, v - d);
        v_hi = min(v_hi, v + d);
    }
    if (u_lo > u_hi || v_lo > v_hi) return {-1, -1};

    for (int u : {u_lo, u_hi}) {
        for (int v : {v_lo, v_hi}) {
            if ((u - v) % 2) continue;
            bool ok = true;
            for (auto& [x, y, d] : ref_nodes) {
                if (max(abs(u - x), abs(v - y)) != d) {
                    ok = false; 
                    break;
                }
            }
            if (ok) return {(u + v) / 2, (u - v) / 2};
        }
    }
    return {-1, -1};
}


// Solution for part two from claude
/*
Explanation:
Set up a "fake" coordinate system, and get two adjacent corners to solve for (i, j).
(Since for (i, j), the distance from these corners are (i + j) and (side - i + j))
Get node 1 coords, and check if there is any shift between (i, j) and the real coords.
For 8 orientations (flipping around 3 axes, x = 0, y = 0, and y = x),
Get node 2 and 3 coords, plus the shift,
if they are equal to the real coords, you've found the answer!
*/
pair<int, int> place_on_grid(const map<int, set<int>>& adj, const set<int>& corners,
                             const array<pair<int, int>, 3>& ref, int target) {
    int A = *corners.begin();
    auto dA = ms_bfs_get_dist(adj, A);
    int B = -1, side = INT_MAX;
    for (int c : corners)
        if (c != A && dA[c] < side) { side = dA[c]; B = c; }   // nearest corner = adjacent one
    auto dB = ms_bfs_get_dist(adj, B);

    auto local = [&](int n) {
        int i = (dA[n] - dB[n] + side) / 2;
        int j = (dA[n] + dB[n] - side) / 2;
        return pair<int, int>{i, j};
    };
    auto apply = [](int o, pair<int, int> p) {
        auto [i, j] = p;
        if (o & 1) swap(i, j);
        if (o & 2) i = -i;
        if (o & 4) j = -j;
        return pair<int, int>{i, j};
    };

    for (int o = 0; o < 8; o++) {
        auto p1 = apply(o, local(1));
        int tx = ref[0].first - p1.first, ty = ref[0].second - p1.second;
        bool ok = true;
        for (int k = 1; k < 3; k++) {
            auto p = apply(o, local(k + 1));
            if (p.first + tx != ref[k].first || p.second + ty != ref[k].second) { ok = false; break; }
        }
        if (ok) {
            auto p = apply(o, local(target));
            return {p.first + tx, p.second + ty};
        }
    }
    return {-1, -1};
}


void solve(const vector<string>& lines) {
    // solution
    map<int, set<int>> adj;
    // size_t n = lines.size();
    set<int> corners;

    for (string s : lines) {
        // get node and list of 
        vector<string> vs = split(s);
        vector<string> conn = split(vs.back(), ',');
        int src = stoi(vs.front());
        int tar;

        auto resolve_corners = [&](const int& node) {
            if (adj[node].size() > 2) {
                if (auto idx = get_idx(corners, node)) {
                    auto it = next(corners.begin(), *idx);
                    corners.erase(it);
                }
            }
            return;
        };

        for (size_t i = 0; i < conn.size(); i++) {
            tar = stoi(conn[i]);
            corners.insert(src);
            corners.insert(tar);
            adj[src].insert(tar);
            adj[tar].insert(src);
            resolve_corners(src);
            resolve_corners(tar);
        }
    }

    for (const auto& [node, neighbors] : adj) {
        if (corners.contains(node)) continue;
        map<int, int> dists = ms_bfs_get_dist(adj, node);
        set<int> dist_to_corners;
        for (const int& c : corners) {
            dist_to_corners.insert(dists[c]);
        }
        if (dist_to_corners.size() == 1) {
            print(node);
            break;
        }
    }
    
    // part 2
    // map<int, int> dists = ms_bfs_get_dist(adj, 2026);
    // vector<tuple<int, int, int>> ref_nodes;
    // ref_nodes.push_back({47, 30, dists[1]});
    // ref_nodes.push_back({29, 59, dists[2]});
    // ref_nodes.push_back({56, 35, dists[3]});
    // print(dists[1]);
    // print(dists[2]);
    // print(dists[3]);
    // map<int, int> dists = ms_bfs_get_dist(adj, 7);
    // ref_nodes.push_back({11, 20, dists[1]});
    // ref_nodes.push_back({10, 22, dists[2]});
    // ref_nodes.push_back({12, 20, dists[3]});
    // pair<int, int> res = locate(ref_nodes);
    // print(res);
    array<pair<int, int>, 3> ref = {{{47, 30}, {29, 59}, {56, 35}}};
    pair<int, int> res = place_on_grid(adj, corners, ref, 2026);
    print(res);

    return; 
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> lines;
    for (string line; getline(cin, line);) lines.push_back(line);

    solve(lines);
}
