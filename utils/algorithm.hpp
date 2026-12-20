#pragma once

#include <map>
#include <set>

using namespace std;


namespace utils {

    map<int, int> ms_bfs_get_dist(const map<int, set<int>>& adj, const int& src);

} // namespace utils
