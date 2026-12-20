#include <map>
#include <set>
#include <queue>

using namespace std;


namespace utils{

    map<int, int> ms_bfs_get_dist(const map<int, set<int>>& adj, const int& src) {
        map<int, int> dist;
        queue<int> q;
        dist[src] = 0;
        q.push(src);

        while (!q.empty()) {
            int curr = q.front();
            q.pop();

            auto it = adj.find(curr);
            if (it == adj.end()) continue;

            for (int neighbor : it->second) {
                if (!dist.contains(neighbor)) {
                    dist[neighbor] = dist[curr] + 1;
                    q.push(neighbor);
                }
            }
        }
        return dist;
    }

} // namespace utils
 